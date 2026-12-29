-- Disposable reference: sample the player HUD state tick P1 0x05D974..0x05DA45 during the silent attract
-- sequence or a Mission 1 replay. A sample opens at the frame-counter read at 0x05D974 (records SP) and
-- closes when the rts at 0x05DA44 reads [SP]. Calls with a player in a vehicle or a 600-frame flag running
-- are always taken (up to a limit); others every Nth.
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
-- MAME 0.273 runs an -autoboot_script twice; a second copy would replace the tap table, leaving the
-- first copy's taps to be garbage-collected mid-run (and both copies sampling with separate state).
if _G.mslug_player_hud_loaded then return end
_G.mslug_player_hud_loaded=true
local every=tonumber(os.getenv("MSLUG_HUD_EVERY") or "59")
local limit=tonumber(os.getenv("MSLUG_HUD_LIMIT") or "30")
local special_limit=tonumber(os.getenv("MSLUG_HUD_SPECIAL_LIMIT") or "40")
local ranges={{0x05d974,0x05da45},{0x0032bc,0x00330b},{0x05e98e,0x05e9fb},{0x0d4320,0x0d4377},{0x0921de,0x0921f1},
    {0x0031f2,0x003237},{0x09f192,0x09f1a3},{0x0022d4,0x0022e3}}
local suppress=false
local open=nil
local seen,taken,special_taken,index=0,0,0,0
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
_G.mslug_player_hud_taps={}
local taps=_G.mslug_player_hud_taps
taps[#taps+1]=program:install_read_tap(0x105c6a,0x105c6b,"hud_entry",function(a,d,m)
    if suppress or open then return end
    local pc=cpu.state["PC"].value
    if pc<0x05d974 or pc>0x05d978 then return end
    suppress=true  -- reads below would re-enter this tap
    local special=program:read_u16(0x10e882)~=0 or program:read_u16(0x10e8a6)~=0 or program:read_u16(0x105c98)~=0
    suppress=false
    if special then
        if special_taken>=special_limit then return end
        special_taken=special_taken+1
    else
        if taken>=limit then return end
        seen=seen+1
        if seen%every~=0 then return end
        taken=taken+1
    end
    suppress=true
    open={sp=cpu.state["SP"].value,special=special,foreign={},vectors={},before=full_work_ram()}
    suppress=false
end)
taps[#taps+1]=program:install_read_tap(0x10e000,0x10ffff,"hud_exit",function(a,d,m)
    if suppress or not open or a~=open.sp then return end
    local q=cpu.state["PC"].value
    if q<0x05da44 or q>0x05da48 then return end
    suppress=true
    local after=full_work_ram()
    suppress=false
    index=index+1
    print(string.format("REFERENCE_PLAYER_HUD %d %08x %d %s %s %s",index,open.sp,open.special and 1 or 0,
        list(open.vectors),list(open.foreign),open.before.." "..after))
    open=nil
end)
taps[#taps+1]=program:install_write_tap(0x100000,0x10ffff,"hud_foreign",function(a,d,m)
    if suppress or not open then return end
    local q=cpu.state["PC"].value
    if in_routine(q) then return end
    if (m & 0xff00)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a,q) end
    if (m & 0x00ff)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a+1,q) end
end)
taps[#taps+1]=program:install_read_tap(0x000060,0x00007f,"hud_vector",function(address,data,mask)
    if suppress or not open or (address & 2)~=0 then return end
    open.vectors[#open.vectors+1]=string.format("%02x",address)
end)
