-- Disposable display reference for the native LSPC model and renderer (docs/runtime-plan.md, M3).
-- Run by tools/capture_display_reference.py only. Everything is observed passively, except in the "inject" mode,
-- which replaces VRAM and palette contents to exercise display features the game does not use.
--
-- Output in MSLUG_DISPLAY_DIR (all words big-endian):
--   state_<tag>.bin   LSPC state, see dump_state: magic "MSDS", registers, VRAM (0x8800 words), both palette banks
--   events_<tag>.txt  every LSPC / palette / system-latch write of the display period, "line hpos address data mask"
--   pixels_<tag>.bin  320x224 RGB888 of the period that started at state_<tag> (its end is the next frame notifier)
--   ram_<n>.bin, state_b<n>.bin  complete work RAM and LSPC state at root wait boundary n (MSLUG_DISPLAY_STATES)
--   frames.txt        "<frame> <boundaries so far>" for every captured frame
-- A display period runs from one frame notifier (start of VBlank, line 240, before the 68000 takes the interrupt) to
-- the next one. The tag is the number of the frame notifier that ends the period.
if _G.mslug_display_loaded then return end
_G.mslug_display_loaded=true
local dir=assert(os.getenv("MSLUG_DISPLAY_DIR"),"MSLUG_DISPLAY_DIR is required"):gsub("\\","/")
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local screen=manager.machine.screens[":screen"]
local items=manager.machine.devices[":spritegen"].items
local function item(name)
    local id=items["0/"..name]
    if not id then error("missing MAME item "..name) end
    return emu.item(id)
end
local vram=item("m_videoram")
local vram_offset,vram_modulo=item("m_vram_offset"),item("m_vram_modulo")
local anim_counter,anim_frames=item("m_auto_animation_counter"),item("m_auto_animation_frame_counter")
local anim_speed,anim_disabled=item("m_auto_animation_speed"),item("m_auto_animation_disabled")
local fixed_source=item("m_fixed_layer_source")

local wanted,stop_at={},0
for a,b in (os.getenv("MSLUG_DISPLAY_FRAMES") or ""):gmatch("(%d+)%-?(%d*)") do
    local first=tonumber(a); local last=tonumber(b) or first
    for f=first,last do wanted[f]=true end
    stop_at=math.max(stop_at,last)
end
local boundary_wanted=tonumber(os.getenv("MSLUG_DISPLAY_BOUNDARY") or "-1")
local boundary_frames=tonumber(os.getenv("MSLUG_DISPLAY_BOUNDARY_FRAMES") or "0")
local states,last_state={},-1   -- boundaries whose start state is dumped
for n in (os.getenv("MSLUG_DISPLAY_STATES") or ""):gmatch("%d+") do
    states[tonumber(n)]=true; last_state=math.max(last_state,tonumber(n))
end
local inject=os.getenv("MSLUG_DISPLAY_INJECT")
if inject=="" then inject=nil end

local suppress=false
local frame=0
local boundary=-1
local waiting=false
local bank,shadow=0,0
local events,pixels_due=nil,nil
local timer_reload,lspc_mode={0,0},0
local map=assert(io.open(dir.."/frames.txt","w"))

local function words(values)
    local out={}
    for i=1,#values do out[i]=string.pack(">I2",values[i] & 0xffff) end
    return table.concat(out)
end
local function write_file(name,data)
    local file=assert(io.open(dir.."/"..name,"wb")); file:write(data); file:close()
end
local function palette_bank(which)
    program:write_u8(which==0 and 0x3a000f or 0x3a001f,0)
    local out={}
    for i=0,0xfff do out[#out+1]=program:read_u16(0x400000+i*2) end
    return words(out)
end
local function dump_state(name)
    suppress=true
    local v={}
    for i=0,0x87ff do v[#v+1]=vram:read(i) end
    local banks=palette_bank(0)..palette_bank(1)
    program:write_u8(bank==0 and 0x3a000f or 0x3a001f,0)
    local function number(value) if value==true then return 1 elseif value==false then return 0 end return value end
    write_file(name,"MSDS"..words({1,vram_offset:read(0),vram_modulo:read(0),lspc_mode,timer_reload[1],timer_reload[2],
        bank,shadow,number(fixed_source:read(0)),anim_counter:read(0),anim_frames:read(0),anim_speed:read(0),
        number(anim_disabled:read(0)),0,0,0})..words(v)..banks)
    suppress=false
end
local function dump_pixels(name)
    local raw,width,height=screen:pixels()
    assert(width==320 and height==224,"unexpected screen size")
    local out={}
    for i=1,#raw,4 do
        local b,g,r=raw:byte(i,i+2)
        out[#out+1]=string.char(r,g,b)
    end
    write_file(name,table.concat(out))
end
local function read_file(path)
    local file=assert(io.open(path,"rb")); local data=file:read("a"); file:close(); return data
end
local function inject_scene(number)
    -- <inject>/scene_<n>.bin: 0x8800 VRAM words then 0x1000 palette words for the active bank.
    local data=read_file(inject.."/scene_"..number..".bin")
    suppress=true
    for i=0,0x87ff do vram:write(i,(string.unpack(">I2",data,i*2+1))) end
    for i=0,0xfff do program:write_u16(0x400000+i*2,(string.unpack(">I2",data,0x11000+i*2+1))) end
    vram_offset:write(0,0x87ff); vram_modulo:write(0,0)
    shadow=number//6%2; program:write_u8(shadow==1 and 0x3a0011 or 0x3a0001,0)
    suppress=false
end

_G.mslug_display_taps={}
local taps=_G.mslug_display_taps
-- MAME 0.273 has no beam position in Lua: derive it from the time since the notifier (line 240, pixel 0).
local PIXEL_CLOCK,LINE_PIXELS,FIRST_LINE,TOTAL_LINES=24000000/4,384,240,264
local period_start=0.0
local function log_event(address,data,mask)
    if not events then return end
    local ok,message=pcall(function()
        local pixel=math.floor((manager.machine.time:as_double()-period_start)*PIXEL_CLOCK+0.5)
        local line=(FIRST_LINE+pixel//LINE_PIXELS)%TOTAL_LINES
        events[#events+1]=string.format("%d %d %06x %04x %04x",line,pixel%LINE_PIXELS,address,data & 0xffff,mask)
    end)
    if not ok then print("DISPLAY_CAPTURE_ERROR "..tostring(message)); manager.machine:exit() end  -- taps swallow errors
end
taps[#taps+1]=program:install_write_tap(0x3c0000,0x3c000f,"display_lspc",function(address,data,mask)
    if suppress then return end
    local replaced=nil
    if inject and events then
        -- Keep the game's own VRAM uploads away from the injected scene: park them at an unused VRAM word. Only
        -- while a scene is shown: the BIOS tests VRAM at power-on.
        if address==0x3c0000 then replaced=0x87ff elseif address==0x3c0004 then replaced=0 end
    end
    log_event(address,replaced or data,mask)
    if address==0x3c0006 then lspc_mode=data & 0xffff
    elseif address==0x3c0008 then timer_reload[1]=data & 0xffff
    elseif address==0x3c000a then timer_reload[2]=data & 0xffff end
    return replaced
end)
taps[#taps+1]=program:install_write_tap(0x400000,0x401fff,"display_palette",function(address,data,mask)
    if not suppress then log_event(address,data,mask) end
end)
taps[#taps+1]=program:install_write_tap(0x3a0000,0x3a001f,"display_latch",function(address,data,mask)
    if suppress or (mask & 0x00ff)==0 then return end
    if address==0x3a000e then bank=0 elseif address==0x3a001e then bank=1
    elseif address==0x3a0000 then shadow=0 elseif address==0x3a0010 then shadow=1 end
    log_event(address,data,mask)
end)
taps[#taps+1]=program:install_read_tap(0x10008a,0x10008d,"display_wait",function(address,data,mask)
    -- Root wait boundary, counted as tools/reference_frame_lockstep.lua does.
    if suppress or ((cpu.state["SR"].value >> 8) & 7)~=0 then return end
    local p=cpu.state["PC"].value
    if p>=0x1650 and p<=0x1656 and address==0x10008c and (mask & 0x00ff)~=0 and not waiting then
        waiting=true
        boundary=boundary+1
        if states[boundary] then
            suppress=true
            local ram={}
            for i=0,0x7fff do ram[#ram+1]=program:read_u16(0x100000+i*2) end
            local host=string.char(program:read_u8(0xd00046),program:read_u8(0xd00034),program:read_u8(0xd00035))
            suppress=false
            write_file("ram_"..boundary..".bin",words(ram)..host)
            dump_state("state_b"..boundary..".bin")
        end
        if boundary==boundary_wanted then
            for f=frame+2,frame+1+boundary_frames do wanted[f]=true end
            stop_at=math.max(stop_at,frame+1+boundary_frames)
            map:write(string.format("boundary %d first_vblank %d\n",boundary,frame+1)); map:flush()
        end
    elseif p>=0x1658 and p<=0x165e and address==0x10008a then
        waiting=false
    end
end)

if os.getenv("MSLUG_FRAME_LOCKSTEP_SCRIPT") then dofile(os.getenv("MSLUG_FRAME_LOCKSTEP_SCRIPT")) end
print("DISPLAY_CAPTURE_READY")
_G.mslug_display_frame=emu.add_machine_frame_notifier(function()
    frame=frame+1
    period_start=manager.machine.time:as_double()
    -- screen:pixels() still returns the previous picture here, so each period's pixels are read one notifier later.
    if pixels_due then dump_pixels("pixels_"..pixels_due..".bin"); pixels_due=nil end
    if events then
        write_file("events_"..frame..".txt",table.concat(events,"\n").."\n")
        map:write(string.format("%d %d\n",frame,boundary)); map:flush()
        events=nil
        pixels_due=frame
    end
    if wanted[frame+1] then
        if inject then inject_scene(frame+1) end
        dump_state("state_"..(frame+1)..".bin")
        events={}
    end
    if frame>stop_at and boundary>=math.max(boundary_wanted,last_state) then
        print("DISPLAY_CAPTURE_DONE")
        manager.machine:exit()
    end
end)
