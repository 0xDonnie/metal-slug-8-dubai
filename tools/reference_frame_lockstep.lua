-- Disposable reference for the whole-frame lockstep check (docs/runtime-plan.md, M1).
-- A frame boundary is the root frame actor's first VBlank poll (P1 0x001650, bclr on 0x10008D, outside
-- interrupts). For boundaries MSLUG_LOCKSTEP_START .. START+COUNT-1 (counted from the first boundary) it
-- prints complete work RAM together with everything external that happened since the previous boundary:
--   LOCKSTEP <n> <irqs> <ports> <late_timers> <bios> <ram>
-- <irqs>   "/"-separated VBlank interrupts (game running), each
--          where|d2|d5|bank|sp|mode|timers|sound_reads|bios_writes|a6|pc
--          where = w (arrived while the root waited) or a (interrupted other code), optionally followed by
--          @ and the hex actor-dispatch ordinal within the pass; a6 and pc are the
--          interrupted A6 (inside the allocator: the most recent frame-loop dispatch actor) and program counter (the
--          stacked PC of the exception frame);
--          timers = nested timer interrupt phases (c callback, t tick, i SYSTEM_IO) as "c.t.i" hex counts;
--          sound_reads = ";"-separated bytes read from 0x320000; bios_writes = ";"-separated addr=byte
--          work-RAM writes made by BIOS PCs (0xC00000..0xC1FFFF), in order.
-- <ports>  first bytes read from 0x300000 / 0x340000 / 0x380000 outside interrupts, "p1.p2.sys" ("-" if unread)
-- <late_timers> timer interrupts (vector 0x68) outside VBlank interrupts, hex
-- <bios>   0xD00046, 0xD00034, 0xD00035 as six hex digits
if _G.mslug_frame_lockstep_loaded then return end
_G.mslug_frame_lockstep_loaded=true
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local start=tonumber(os.getenv("MSLUG_LOCKSTEP_START") or "1500")
local count=tonumber(os.getenv("MSLUG_LOCKSTEP_COUNT") or "120")
local diag=os.getenv("MSLUG_LOCKSTEP_DIAG")=="1"
local suppress=false
local boundary=-1
local waiting=false
local bank=0
local interval=nil
local irq=nil
local dispatched_actor=nil
local dispatch_ordinal=0
local function pc() return cpu.state["PC"].value end
local function in_interrupt() return ((cpu.state["SR"].value >> 8) & 7) ~= 0 end
local function list(t,sep) return #t>0 and table.concat(t,sep) or "-" end
local function fresh() return {irqs={},ports={"-","-","-"},late=0} end
local function full_work_ram()
    local bytes={}
    for i=0,65535 do bytes[#bytes+1]=string.format("%02x",program:read_u8(0x100000+i)) end
    return table.concat(bytes)
end
interval=fresh()
_G.mslug_frame_lockstep_taps={}
local taps=_G.mslug_frame_lockstep_taps
-- Track the actor selected by the scheduler before its handler runs. The allocator may temporarily use A6
-- for a different parent, and its call stack need not have the simple 0x234A shape previously assumed.
taps[#taps+1]=program:install_read_tap(0x100000,0x10ffff,"lockstep_dispatch_actor",function(address,data,mask)
    if suppress or boundary<start-1 or boundary>=start+count or in_interrupt() then return end
    local p=pc()
    if p>=0x246e and p<=0x2470 then
        local a6=cpu.state["A6"].value
        if address==a6 then
            dispatched_actor=a6
            dispatch_ordinal=dispatch_ordinal+1
            if diag and boundary>=start and boundary<start+count then
                suppress=true
                print(string.format("LOCKSTEP_ACTOR %d %08x %08x",boundary,a6,program:read_u32(a6)))
                suppress=false
            end
        end
    end
end)
-- The queue event log is diagnostic only; it neither reads audio devices nor changes the lockstep input.
-- Restrict it to captured intervals so the work-RAM writes can be placed around the recorded interrupts.
if diag then
taps[#taps+1]=program:install_write_tap(0x105ad8,0x105aff,"lockstep_sound_queue",function(address,data,mask)
    if suppress or boundary<start or boundary>=start+count then return end
    suppress=true
    local read=program:read_u16(0x105af8)
    local write=program:read_u16(0x105afa)
    print(string.format("LOCKSTEP_QUEUE %d %06x %08x %08x %06x %04x %04x %04x %04x %s",
        boundary,pc(),dispatched_actor or 0,cpu.state["A6"].value,address,data & 0xffff,mask & 0xffff,
        read,write,irq and irq.phase or "-"))
    suppress=false
end)
end
-- Boundary (wait entry) and wait exit.
taps[#taps+1]=program:install_read_tap(0x10008a,0x10008d,"lockstep_wait",function(address,data,mask)
    if suppress or in_interrupt() then return end
    local p=pc()
    if p>=0x1650 and p<=0x1656 and address==0x10008c and (mask & 0x00ff)~=0 and not waiting then
        waiting=true
        boundary=boundary+1
        if boundary>=start and boundary<start+count then
            suppress=true
            local irqs={}
            for _,r in ipairs(interval.irqs) do
                irqs[#irqs+1]=string.format("%s|%08x|%08x|%d|%08x|%s|%x.%x.%x|%s|%s|%08x|%06x",r.where,r.d2,r.d5,r.bank,r.sp,
                    r.mode,r.timers.c,r.timers.t,r.timers.i,list(r.sound,";"),list(r.bios,";"),r.a6,r.ipc)
            end
            local bios=string.format("%02x%02x%02x",program:read_u8(0xd00046),program:read_u8(0xd00034),program:read_u8(0xd00035))
            print(string.format("LOCKSTEP %d %s %s %x %s %s",boundary,list(irqs,"/"),table.concat(interval.ports,"."),
                interval.late,bios,full_work_ram()))
            suppress=false
        end
        interval=fresh()
        dispatch_ordinal=0
    elseif p>=0x1658 and p<=0x165e and address==0x10008a then
        waiting=false
    end
end)
-- VBlank interrupt: opens at the 0x3C000C acknowledge with the game running, closes at the final 0x3C0000 restore.
taps[#taps+1]=program:install_write_tap(0x3c0000,0x3c000f,"lockstep_irq",function(address,data,mask)
    if suppress then return end
    local p=pc()
    if address==0x3c000c and not irq and (data & 0xffff)==4 and p>=0x0ede and p<=0x0ee6 then
        if (program:read_u8(0x10fd80) & 0x80)==0 then return end
        suppress=true
        local sp=cpu.state["SP"].value
        local ipc=program:read_u32(sp+2)
        local a6=cpu.state["A6"].value
        -- Both the direct and nested allocator can run with A6 set to a parent rather than the caller.
        if ipc>=0x22e4 and ipc<0x234e and dispatched_actor then
            a6=dispatched_actor
        end
        suppress=false
        local where=waiting and "w" or "a"
        if not waiting then
            local pre_fetch=ipc==0x2468 or ipc==0x246e or ipc==0x2476
            if pre_fetch then where=string.format("a@%x",dispatch_ordinal+1)
            elseif ipc==0x2470 then where=string.format("a@%x",dispatch_ordinal)
            elseif a6==dispatched_actor and a6~=0x1010a4 and dispatch_ordinal>0 then
                where=string.format("a@%x",dispatch_ordinal)
            end
        end
        irq={where=where,d2=cpu.state["D2"].value,d5=cpu.state["D5"].value,bank=bank,
             sp=sp,mode="-",timers={c=0,t=0,i=0},phase="c",sound={},bios={},a6=a6,ipc=ipc}
        return
    end
    if irq and address==0x3c0000 and irq.phase=="i" and p>=0x0f48 and p<=0x0f4e then
        interval.irqs[#interval.irqs+1]=irq
        irq=nil
    end
end)
taps[#taps+1]=program:install_read_tap(0x3c0006,0x3c0007,"lockstep_mode",function(address,data,mask)
    if suppress or not irq then return end
    local p=pc()
    if p>=0x0f28 and p<=0x0f2e then irq.mode=string.format("%04x",data & 0xffff) end
end)
taps[#taps+1]=program:install_write_tap(0x3a000e,0x3a001f,"lockstep_palette_bank",function(address,data,mask)
    if suppress or (mask & 0x00ff)==0 then return end
    if address==0x3a000e then bank=0 elseif address==0x3a001e then bank=1 end
end)
taps[#taps+1]=program:install_read_tap(0x320000,0x320001,"lockstep_sound_read",function(address,data,mask)
    if suppress or not irq then return end
    irq.sound[#irq.sound+1]=string.format("%02x",(data>>8) & 0xff)
end)
taps[#taps+1]=program:install_write_tap(0x100000,0x10ffff,"lockstep_bios_ram",function(a,d,m)
    if suppress or not irq then return end
    local q=pc()
    if q<0xc00000 or q>0xc1ffff then return end
    if (m & 0xff00)~=0 then irq.bios[#irq.bios+1]=string.format("%06x=%02x",a,(d>>8) & 0xff) end
    if (m & 0x00ff)~=0 then irq.bios[#irq.bios+1]=string.format("%06x=%02x",a+1,d & 0xff) end
end)
taps[#taps+1]=program:install_read_tap(0x000060,0x00007f,"lockstep_vector",function(address,data,mask)
    if suppress or (address & 2)~=0 or address~=0x68 then return end
    if irq then irq.timers[irq.phase]=irq.timers[irq.phase]+1 else interval.late=interval.late+1 end
end)
taps[#taps+1]=program:install_read_tap(0x10008a,0x10008b,"lockstep_tick_entry",function(address,data,mask)
    if suppress or not irq then return end
    local p=pc()
    if p>=0x1450 and p<=0x1456 and (mask & 0xff00)~=0 then irq.phase="t" end
end)
taps[#taps+1]=program:install_write_tap(0x10008c,0x10008d,"lockstep_tick_exit",function(address,data,mask)
    if suppress or not irq then return end
    local p=pc()
    if p>=0x14de and p<=0x14e4 then irq.phase="i" end
end)
local function port(slot)
    return function(address,data,mask)
        if suppress or in_interrupt() or interval.ports[slot]~="-" then return end
        local byte=(address & 1)==0 and ((data>>8) & 0xff) or (data & 0xff)
        if (mask & 0xff00)~=0 and (address & 1)==0 then byte=(data>>8) & 0xff elseif (mask & 0x00ff)~=0 then byte=data & 0xff end
        interval.ports[slot]=string.format("%02x",byte)
    end
end
taps[#taps+1]=program:install_read_tap(0x300000,0x300001,"lockstep_p1",port(1))
taps[#taps+1]=program:install_read_tap(0x340000,0x340001,"lockstep_p2",port(2))
taps[#taps+1]=program:install_read_tap(0x380000,0x380001,"lockstep_sys",port(3))
