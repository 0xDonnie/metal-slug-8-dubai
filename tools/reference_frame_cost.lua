-- Measure how long the 68000 needs for each part of a logic frame. Run by tools/measure_frame_cost.py only.
-- Instruction fetches and hardware writes are observed passively; only the scenario's buttons, coins and work RAM bytes
-- are written. Cycles are 12 MHz clocks. Interrupts are taken out of every other figure.
--
-- Lines of MSLUG_COST_OUT, `f` being the frame notifier's count:
--   A <handler>:<cycles>/<draws>,<columns>[x] ...   the frame's actors in order, with the sprites and sprite columns each one
--                                       added to the list; x: the actor left that state
--   F f <root> <palette> <staging> <words> <sprites> <unused>   root and scheduler without actors; the palette update; the sprite
--                                       staging with the VRAM words it wrote and the entries of its list
--   I f <cycles> <words> <flip> <palettes>    a VBlank interrupt: VRAM words, whether it took over a new frame, palettes
--                                       copied (-1: none due)
--   N f <timers> <cycles> <callback>    the next frame starts: raster interrupts since the last one
-- With MSLUG_COST_PLAY, the path of reference_full_play.lua, that script plays (MSLUG_PLAY_*) and decides when to stop.
local play=os.getenv("MSLUG_COST_PLAY") or ""
if play~="" then dofile(play) end
-- A collection that starts inside a memory tap frees values still in use, so the notifier below runs it instead.
collectgarbage("stop")
local out=assert(io.open(assert(os.getenv("MSLUG_COST_OUT")),"w"))
local stop=tonumber(os.getenv("MSLUG_COST_STOP"))
local machine=manager.machine
local cpu=machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local pc,a6=cpu.state["CURPC"],cpu.state["A6"]
local fields={coin1=machine.ioport.ports[":AUDIO_COIN"]:field(1),start1=machine.ioport.ports[":edge:joy:START"]:field(1)}
local bits={up=1,down=2,left=4,right=8,a=0x10,b=0x20,c=0x40,d=0x80}
for name,bit in pairs(bits) do fields[name]=machine.ioport.ports[":edge:joy:JOY1"]:field(bit) end
local r8,r16,r32=function(a) return program:read_u8(a) end,function(a) return program:read_u16(a) end,function(a) return program:read_u32(a) end

-- MSLUG_COST_EVENTS "<frame>:<button>:<frames>,..."; MSLUG_COST_SCRIPT, a file in display_probe's input format, starts
-- MSLUG_COST_SHIFT frames in: "<period>:<pad>[:<start>]" and "<period>:<address>=<bytes>".
local events,pads,pokes={},{},{}
for at,name,length in (os.getenv("MSLUG_COST_EVENTS") or ""):gmatch("(%d+):(%w+):(%d+)") do
    events[#events+1]={at=tonumber(at),field=assert(fields[name]),length=tonumber(length)}
end
local function script(text,shift)
    for item in text:gmatch("[^,%s]+") do
        local at,rest=item:match("^(%d+):(.*)$")
        at=tonumber(at)+shift
        local address,bytes=rest:match("^(%x+)=(%x+)$")
        if address then
            for n=1,#bytes//2 do pokes[#pokes+1]={at=at,address=tonumber(address,16)+n-1,value=tonumber(bytes:sub(2*n-1,2*n),16)} end
        else
            local pad,start=rest:match("^(%x+):?(%x*)")
            pads[#pads+1]={at=at,pad=tonumber(pad,16),start=start~="" and tonumber(start,16) or 0}
        end
    end
end
local file=os.getenv("MSLUG_COST_SCRIPT")
if file and file~="" then script(assert(io.open(file)):read("a"),tonumber(os.getenv("MSLUG_COST_SHIFT"))) end
script(os.getenv("MSLUG_COST_POKES") or "",0)

local frame,stolen=0,0
local function raw() local t=machine.time; return t.seconds*12000000+math.floor(t.attoseconds/1e18*12000000+.5) end
local function now() return raw()-stolen end

local started,last,handler,actor,sum,line=nil,nil,0,0,0,{}
local draws,columns=0,0
local function drawn()      -- the list being filled: 4 bytes for every sprite, 12 for every column
    local list=r8(0x106656)>=0x80 and 0x107c2e or 0x106658
    return r16(list+0x15d2)//4,r16(list+0x11d0)//12
end
local palette_at,staging_at,palette,words,sprites=nil,nil,0,0,0
local vblank,nested,kept,due,timer=nil,0,0,-1,nil
local timers,timer_cycles,callback=0,0,0
local function close_actor(t)
    if last then
        local d,c=drawn()
        line[#line+1]=string.format("%x:%d/%d,%d%s",handler,t-last,d-draws,c-columns,r32(actor)~=handler and "x" or "")
        sum=sum+t-last
    end
    last=nil
end
local taps
local function arm() taps={
    -- jsr (A0) of the scheduler, 0x002470
    program:install_read_tap(0x2470,0x2471,"dispatch",function()
        local t=now()
        if last and t-last<20 then return end
        close_actor(t); actor=a6.value; handler=r32(actor); last=t; draws,columns=drawn()
    end),
    program:install_read_tap(0x82462,0x82463,"palette",function()
        if palette_at or not started then return end
        local t=now(); close_actor(t); palette_at=t
    end),
    program:install_write_tap(0x3c0000,0x3c0005,"registers",function()
        local p=pc.value
        if p==0x15c0 and palette_at and not staging_at then
            staging_at=now(); palette=staging_at-palette_at; words=0
            local list=r8(0x106656)>=0x80 and 0x107c2e or 0x106658
            sprites=r16(list+0x15d2)//4
        elseif p==0x1648 and staging_at then
            out:write("A ",table.concat(line," "),"\n")
            out:write(string.format("F %d %d %d %d %d %d 0\n",frame,palette_at-started-sum,palette,now()-staging_at,words,sprites))
            started=nil
        elseif p==0x1664 and not started then
            out:write(string.format("N %d %d %d %x\n",frame,timers,timer_cycles,callback))
            started=now(); timers=0; timer_cycles=0; sum=0; line={}; last=nil; palette_at=nil; staging_at=nil
        end
    end),
    program:install_write_tap(0x3c0002,0x3c0003,"vram",function() if not timer then words=words+1 end end),
    -- the VBlank interrupt 0x000EDE..0x000F53 and the timer interrupt 0x000F54..0x000FAD, between its first instruction
    -- and the fetch of its last MOVEM; the constants are the exception's own cycles and the instructions after the tap
    program:install_read_tap(0xede,0xedf,"vblank",function()
        if vblank then return end
        vblank=raw(); nested=0; kept=words; words=0; due=-1
        if r8(0x10c247)~=0 then due=0; for slot=0,255 do if r8(0x10a21a+slot*32)>=0x80 then due=due+1 end end end
    end),
    program:install_read_tap(0xf4e,0xf4f,"vblank_end",function()
        if not vblank then return end
        local cycles=raw()-vblank-nested+196
        vblank=nil; stolen=stolen+cycles
        out:write(string.format("I %d %d %d %d %d\n",frame,cycles,words,r8(0x10008d)>>7,due))
        words=kept
    end),
    program:install_read_tap(0xf68,0xf69,"timer",function() if not timer then timer=raw() end end),
    program:install_read_tap(0xfa8,0xfa9,"timer_end",function()
        if not timer then return end
        local cycles=raw()-timer+118
        timer=nil; stolen=stolen+cycles; timers=timers+1; timer_cycles=timer_cycles+cycles; callback=r32(0x10000a)
        if vblank then nested=nested+cycles end
    end),
} end

subscription=emu.add_machine_frame_notifier(function()
    frame=frame+1
    if frame%300==0 then collectgarbage("collect"); collectgarbage("stop") end
    -- The game's bank switches make MAME drop taps, so they are renewed in every frame.
    if frame==700 then arm() elseif taps then for _,tap in ipairs(taps) do tap:reinstall() end end
    for _,event in ipairs(events) do
        if frame==event.at then event.field:set_value(1) elseif frame==event.at+event.length then event.field:set_value(0) end
    end
    for _,change in ipairs(pads) do if frame==change.at then
        for name,bit in pairs(bits) do fields[name]:set_value(change.pad&bit~=0 and 1 or 0) end
        fields.start1:set_value(change.start&1)
    end end
    for _,poke in ipairs(pokes) do if frame==poke.at then program:write_u8(poke.address,poke.value) end end
    if play=="" and frame>=stop then out:close(); print("FRAME_COST_DONE"); machine:exit() end
end)
if play~="" then finished=emu.add_machine_stop_notifier(function() out:close(); print("FRAME_COST_DONE") end) end
