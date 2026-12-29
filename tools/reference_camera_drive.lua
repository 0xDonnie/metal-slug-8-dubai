-- Disposable reference: sample the player-follow camera driver P1 0x08F980..0x08FAF9 (player probe
-- 0x08FC02, follow delta, camera tick 0x09B228 and script tail 0x09B382..0x09B3F7) during the
-- silent attract sequence or a Mission 1 replay. A sample opens at the +0x67BA read at 0x08FC02
-- called from 0x08F980 (recording A6 and SP) and closes when the script's final rts at 0x09B3F6
-- reads the driver's return slot or the tick's return slot. It records complete work RAM at both
-- points, LSPC and watchdog writes with PC, interrupt-vector fetches, and foreign work-RAM writes.
-- MAME 0.273 runs an -autoboot_script twice; a second copy would replace the tap table, leaving the
-- first copy's taps to be garbage-collected mid-run (and both copies sampling with separate state).
if _G.mslug_camera_drive_loaded then return end
_G.mslug_camera_drive_loaded=true
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local every=tonumber(os.getenv("MSLUG_DRIVE_EVERY") or "13")
local special_limit=tonumber(os.getenv("MSLUG_DRIVE_SPECIAL_LIMIT") or "40")
local limit=tonumber(os.getenv("MSLUG_DRIVE_LIMIT") or "60")
local ranges={{0x08f980,0x08fafa},{0x08fc02,0x08fc85},{0x0022d4,0x0022e3},{0x092882,0x092897},{0x09ae3c,0x09b17f},
    {0x09b228,0x09b381},{0x096aea,0x096b11},{0x002eda,0x002f59},{0x09b382,0x09b663},{0x09ae2a,0x09ae3b},{0x09b052,0x09b131},{0x085e56,0x085ec7},{0x000d5e,0x000d91},
    {0x096a74,0x096aa9},{0x096b12,0x096b3d},{0x096ed0,0x096f35},{0x0966f4,0x09679f},
    {0x096c62,0x096e7b},{0x096842,0x096a73},{0x096f36,0x09701b},{0x0537d6,0x0537eb}}
local suppress=false
local open=nil
local seen,special_taken,taken=0,0,0
local function in_routine(pc)
    for _,r in ipairs(ranges) do if pc>=r[1] and pc<=r[2] then return true end end
    return false
end
local function full_work_ram()
    local bytes={}
    for i=0,65535 do bytes[#bytes+1]=string.format("%02x",program:read_u8(0x100000+i)) end
    return table.concat(bytes)
end
local function list(t) return #t>0 and table.concat(t,";") or "-" end
-- Whether this call is worth sampling more often: the script may do more than hold at a wait (the
-- follow step runs first, so waits within 8 px of release count), or a player is absent, respawning
-- or joined as player 2.
local function special()
    local p1=program:read_u32(0x101494)
    if p1==0x0000214a or p1==0x00092c38 or program:read_u32(0x10153c)~=0x0000214a then return true end
    local ptr=program:read_u32(0x10e766)
    if ptr>=0x100000 and ptr<0x200000 then return true end
    local cmd=program:read_u16(ptr)
    if cmd==0x40 then return false end
    if cmd~=0x24 then return true end
    return (program:read_u16(ptr+4)<<16)<=program:read_u32(0x10e7a0)+0x80000
end
-- All taps are installed once and gated by `open`: installing or removing taps from inside tap
-- callbacks intermittently crashed MAME 0.273.
_G.mslug_camera_drive_taps={}
local taps=_G.mslug_camera_drive_taps
taps[#taps+1]=program:install_read_tap(0x10e7ba,0x10e7bb,"drive_entry",function(address,data,mask)
    if suppress or open or taken>=limit then return end
    local pc=cpu.state["PC"].value
    if pc<0x08fc02 or pc>0x08fc08 then return end
    suppress=true
    local from_driver=program:read_u32(cpu.state["SP"].value)==0x08f984
    local is_special=from_driver and special()
    suppress=false
    if not from_driver then return end
    local take
    if is_special then take=special_taken<special_limit if take then special_taken=special_taken+1 end
    else seen=seen+1 take=seen%every==0 and taken-special_taken<limit-special_limit end
    if not take then return end
    local sp=cpu.state["SP"].value
    suppress=true
    open={sp=sp,a6=cpu.state["A6"].value,special=is_special,writes={},foreign={},vectors={},before=full_work_ram()}
    suppress=false
end)
taps[#taps+1]=program:install_read_tap(0x10e000,0x10ffff,"drive_exit",function(a,d,m)
    if suppress or not open or a<open.sp or a>open.sp+7 then return end
    local q=cpu.state["PC"].value
    if q<0x09b3f6 or q>0x09b3fa then return end
    suppress=true
    local after=full_work_ram()
    suppress=false
    taken=taken+1
    print(string.format("REFERENCE_CAMERA_DRIVE %d %08x %08x %s %s %s %s %s",taken,open.sp,open.a6,open.special and 1 or 0,
        list(open.writes),list(open.vectors),list(open.foreign),open.before.." "..after))
    open=nil
end)
taps[#taps+1]=program:install_write_tap(0x100000,0x10ffff,"drive_foreign",function(a,d,m)
    if suppress or not open then return end
    local q=cpu.state["PC"].value
    if in_routine(q) then return end
    if (m & 0xff00)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a,q) end
    if (m & 0x00ff)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a+1,q) end
end)
taps[#taps+1]=program:install_write_tap(0x3c0000,0x3c000f,"drive_lspc",function(address,data,mask)
    if suppress or not open then return end
    open.writes[#open.writes+1]=string.format("%06x:%04x:%04x:%x",address,data & 0xffff,mask,cpu.state["PC"].value)
end)
taps[#taps+1]=program:install_write_tap(0x300000,0x300001,"drive_watchdog",function(address,data,mask)
    if suppress or not open then return end
    open.writes[#open.writes+1]=string.format("300001:%04x:%04x:%x",data & 0xff,mask,cpu.state["PC"].value)
end)
taps[#taps+1]=program:install_read_tap(0x000060,0x00007f,"drive_vector",function(address,data,mask)
    if suppress or not open or (address & 2)~=0 then return end
    open.vectors[#open.vectors+1]=string.format("%02x",address)
end)
