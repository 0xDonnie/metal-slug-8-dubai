-- Disposable reference: sample the mission actor's per-frame routine P1 0x08F95C (input latch, combat
-- tick, HUD state, checkpoint tick, category count, ladder clear, camera driver and the terrain slot tick)
-- during the silent attract sequence or a Mission 1 replay.
-- A sample opens at the 0x10E7E2 read at 0x09F108 when [SP] is 0x08F962 (the latch called from 0x08F95C),
-- recording A6 and the routine's return slot SP+4; it closes when that slot is read by the final rts at
-- 0x0989E0 (terrain slot tick) or 0x09B3F6 (camera tick reached by jmp when no player is present).
-- Interrupt code is identified by state rather than PC lists: from an interrupt-vector fetch until the rte
-- that reads back that frame, every work-RAM and register write is marked as interrupt-owned.
-- MAME 0.273 runs an -autoboot_script twice; a second copy would replace the tap table, leaving the
-- first copy's taps to be garbage-collected mid-run (and both copies sampling with separate state).
if _G.mslug_mission_frame_loaded then return end
_G.mslug_mission_frame_loaded=true
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local every=tonumber(os.getenv("MSLUG_FRAME_EVERY") or "53")
local limit=tonumber(os.getenv("MSLUG_FRAME_LIMIT") or "40")
local special_limit=tonumber(os.getenv("MSLUG_FRAME_SPECIAL_LIMIT") or "30")
local suppress=false
local open=nil
local irq_sp=nil
local seen,taken,special_taken,index=0,0,0,0
local function full_work_ram()
    local bytes={}
    for i=0,65535 do bytes[#bytes+1]=string.format("%02x",program:read_u8(0x100000+i)) end
    return table.concat(bytes)
end
local function list(t) return #t>0 and table.concat(t,";") or "-" end
-- Worth sampling more often: a player absent or respawning, a vehicle, a checkpoint about to advance, or the
-- camera script about to do more than hold a wait.
local function special()
    local p1=program:read_u32(0x101494)
    if p1==0x0000214a or p1==0x00092c38 then return true end
    if program:read_u16(0x10e882)~=0 or program:read_u16(0x10e8a6)~=0 then return true end
    local checkpoint=program:read_u32(0x10c328)
    if program:read_u8(0x10c32c)~=0 and checkpoint~=0 and program:read_u16(0x10e7a0)>=program:read_u16(checkpoint+0x0c) then
        return true
    end
    local ptr=program:read_u32(0x10e766)
    if ptr>=0x100000 and ptr<0x200000 then return true end
    local cmd=program:read_u16(ptr)
    if cmd==0x40 then return false end
    if cmd~=0x24 then return true end
    return (program:read_u16(ptr+4)<<16)<=program:read_u32(0x10e7a0)+0x80000
end
_G.mslug_mission_frame_taps={}
local taps=_G.mslug_mission_frame_taps
taps[#taps+1]=program:install_read_tap(0x10e7e2,0x10e7e3,"frame_entry",function(a,d,m)
    if suppress or open then return end
    local pc=cpu.state["PC"].value
    if pc<0x09f108 or pc>0x09f10c then return end
    suppress=true  -- reads below would re-enter taps
    local sp=cpu.state["SP"].value
    local ours=program:read_u32(sp)==0x08f962
    local is_special=ours and special()
    suppress=false
    if not ours then return end
    if is_special then
        if special_taken>=special_limit then return end
        special_taken=special_taken+1
    else
        if taken-special_taken>=limit then return end
        seen=seen+1
        if seen%every~=0 then return end
    end
    taken=taken+1
    suppress=true
    open={slot=sp+4,a6=cpu.state["A6"].value,special=is_special,writes={},foreign={},vectors={},before=full_work_ram()}
    suppress=false
end)
taps[#taps+1]=program:install_read_tap(0x10e000,0x10ffff,"frame_stack",function(a,d,m)
    if suppress or not open then return end
    local q=cpu.state["PC"].value
    if irq_sp then
        if a>=irq_sp-8 and a<=irq_sp+8 then
            suppress=true
            local rte=program:read_u16(q)==0x4e73 or program:read_u16(q-2)==0x4e73
            suppress=false
            if rte then irq_sp=nil end
        end
        return
    end
    if a~=open.slot then return end
    if not ((q>=0x0989e0 and q<=0x0989e4) or (q>=0x09b3f6 and q<=0x09b3fa)) then return end
    suppress=true
    local after=full_work_ram()
    suppress=false
    index=index+1
    print(string.format("REFERENCE_MISSION_FRAME %d %08x %08x %d %s %s %s %s",index,open.slot-4,open.a6,open.special and 1 or 0,
        list(open.writes),list(open.vectors),list(open.foreign),open.before.." "..after))
    open=nil
end)
taps[#taps+1]=program:install_write_tap(0x100000,0x10ffff,"frame_foreign",function(a,d,m)
    if suppress or not open or not irq_sp then return end
    local q=cpu.state["PC"].value
    if (m & 0xff00)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a,q) end
    if (m & 0x00ff)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a+1,q) end
end)
taps[#taps+1]=program:install_write_tap(0x3c0000,0x3c000f,"frame_lspc",function(address,data,mask)
    if suppress or not open then return end
    open.writes[#open.writes+1]=string.format("%06x:%04x:%04x:%s",address,data & 0xffff,mask,irq_sp and "i" or "m")
end)
taps[#taps+1]=program:install_write_tap(0x300000,0x300001,"frame_watchdog",function(address,data,mask)
    if suppress or not open then return end
    open.writes[#open.writes+1]=string.format("300001:%04x:%04x:%s",data & 0xff,mask,irq_sp and "i" or "m")
end)
taps[#taps+1]=program:install_read_tap(0x000060,0x00007f,"frame_vector",function(address,data,mask)
    if suppress or not open or (address & 2)~=0 then return end
    open.vectors[#open.vectors+1]=string.format("%02x",address)
    if not irq_sp then irq_sp=cpu.state["SP"].value end
end)
