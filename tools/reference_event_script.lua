-- Disposable reference: sample frame-loop dispatches of the mission event-script actors (handlers 0x0906D6,
-- 0x0906E0, 0x090B82, 0x090B98) during the silent attract sequence or a Mission 1 replay.
-- A sample opens when the frame loop reads the handler at 0x00246E (records A6) and closes when control is
-- back at 0x002472 (rts, or the despawn path 0x0023B0 bra) and reads A6+8 (records the resume A6).
-- Dispatches about to do more than wait are always taken (up to a limit): a progress threshold or timer about
-- to release, a condition wait (every 5th), a sub-script about to fire or expire, an init handler, or a dead
-- parent. Interrupt-owned writes are marked from the vector fetch to the rte that reads back the frame.
if _G.mslug_event_script_loaded then return end
_G.mslug_event_script_loaded=true
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local every=tonumber(os.getenv("MSLUG_EVENT_EVERY") or "97")
local limit=tonumber(os.getenv("MSLUG_EVENT_LIMIT") or "20")
local special_limit=tonumber(os.getenv("MSLUG_EVENT_SPECIAL_LIMIT") or "60")
local handlers={[0x0906d6]=true,[0x0906e0]=true,[0x090b82]=true,[0x090b98]=true}
local suppress=false
local open=nil
local irq_sp=nil
local seen,taken,special_taken,cond_seen,index=0,0,0,0,0
local function full_work_ram()
    local bytes={}
    for i=0,65535 do bytes[#bytes+1]=string.format("%02x",program:read_u8(0x100000+i)) end
    return table.concat(bytes)
end
local function list(t) return #t>0 and table.concat(t,";") or "-" end
local function special(a6,handler)
    if handler==0x0906d6 or handler==0x090b82 then return true end
    local parent=program:read_u32(a6+0x0c)
    if parent~=0 and program:read_u32(parent)==0x0000214a then return true end
    local script=program:read_u32(a6+0x6c)
    local progress=program:read_u16(0x10e7a0)
    local timer=program:read_u16(a6+0x70)
    if handler==0x090b98 then
        return timer==0 or program:read_u16(script+6)<progress
    end
    local cmd=program:read_u8(script)
    if cmd==0 then return progress>=program:read_u16(script+2) end
    if cmd==1 then return timer<=1 end
    if cmd==2 then cond_seen=cond_seen+1 return cond_seen%5==0 end
    return false
end
_G.mslug_event_script_taps={}
local taps=_G.mslug_event_script_taps
taps[#taps+1]=program:install_read_tap(0x100000,0x10ffff,"event_ram",function(a,d,m)
    if suppress then return end
    local q=cpu.state["PC"].value
    if open then
        if irq_sp then
            if a>=irq_sp-8 and a<=irq_sp+8 and a>=0x10e000 then
                suppress=true
                local rte=program:read_u16(q)==0x4e73 or program:read_u16(q-2)==0x4e73
                suppress=false
                if rte then irq_sp=nil end
            end
            return
        end
        if q<0x002472 or q>0x002476 then return end
        local a6=cpu.state["A6"].value
        if a~=a6+8 then return end
        suppress=true
        local after=full_work_ram()
        suppress=false
        index=index+1
        print(string.format("REFERENCE_EVENT_SCRIPT %d %08x %08x %06x %08x %d %s %s %s %s",index,open.sp,open.a6,open.handler,a6,
            open.special and 1 or 0,list(open.writes),list(open.vectors),list(open.foreign),open.before.." "..after))
        open=nil
        return
    end
    if q<0x00246e or q>0x002470 then return end
    local a6=cpu.state["A6"].value
    if a~=a6 then return end
    suppress=true
    local handler=program:read_u32(a6)
    local take=false
    local is_special=false
    if handlers[handler] then
        is_special=special(a6,handler)
        if is_special then
            if special_taken<special_limit then special_taken=special_taken+1 take=true end
        else
            seen=seen+1
            if seen%every==0 and taken<limit then taken=taken+1 take=true end
        end
    end
    if take then
        open={sp=cpu.state["SP"].value,a6=a6,handler=handler,special=is_special,writes={},foreign={},vectors={},before=full_work_ram()}
    end
    suppress=false
end)
taps[#taps+1]=program:install_write_tap(0x100000,0x10ffff,"event_foreign",function(a,d,m)
    if suppress or not open or not irq_sp then return end
    local q=cpu.state["PC"].value
    if (m & 0xff00)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a,q) end
    if (m & 0x00ff)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a+1,q) end
end)
taps[#taps+1]=program:install_write_tap(0x3c0000,0x3c000f,"event_lspc",function(address,data,mask)
    if suppress or not open then return end
    open.writes[#open.writes+1]=string.format("%06x:%04x:%04x:%s",address,data & 0xffff,mask,irq_sp and "i" or "m")
end)
taps[#taps+1]=program:install_read_tap(0x000060,0x00007f,"event_vector",function(address,data,mask)
    if suppress or not open or (address & 2)~=0 then return end
    open.vectors[#open.vectors+1]=string.format("%02x",address)
    if not irq_sp then irq_sp=cpu.state["SP"].value end
end)
