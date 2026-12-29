-- Disposable reference: sample the player input latch P1 0x09F106..0x09F191 (with any installed override
-- function) and the actor category count P1 0x0906A4..0x0906D5 during the silent attract sequence or a
-- Mission 1 replay.
--   latch: opens at the 0x10E7E2 read at 0x09F108 (records SP), closes when the final rts at 0x09F190
--          reads the caller's return slot; calls with an override installed are always taken.
--   count: opens at the first counter write at 0x0906AA (write taps fire before the write commits;
--          records A6), closes when the rts at 0x0906D4 reads [SP].
-- All taps are installed once and gated by state (tap changes inside callbacks crashed MAME 0.273).
-- MAME 0.273 runs an -autoboot_script twice; a second copy would replace the tap table, leaving the
-- first copy's taps to be garbage-collected mid-run (and both copies sampling with separate state).
if _G.mslug_player_input_loaded then return end
_G.mslug_player_input_loaded=true
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local latch_every=tonumber(os.getenv("MSLUG_INPUT_LATCH_EVERY") or "41")
local latch_limit=tonumber(os.getenv("MSLUG_INPUT_LATCH_LIMIT") or "40")
local override_limit=tonumber(os.getenv("MSLUG_INPUT_OVERRIDE_LIMIT") or "40")
local count_every=tonumber(os.getenv("MSLUG_INPUT_COUNT_EVERY") or "43")
local count_limit=tonumber(os.getenv("MSLUG_INPUT_COUNT_LIMIT") or "30")
local ranges={{0x09f0dc,0x09f3bf},{0x0022d4,0x0022e3},{0x055fd0,0x055fd3},{0x08fba2,0x08fbb5},{0x0a3796,0x0a3799},
    {0x0a84de,0x0a84e1},{0x0bfd72,0x0bfd75},{0x0c1752,0x0c1755},{0x0c5280,0x0c528b},{0x0906a4,0x0906d5}}
local suppress=false
local open=nil
local latch_seen,latch_taken,override_taken,count_seen,count_taken,index=0,0,0,0,0,0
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
_G.mslug_player_input_taps={}
local taps=_G.mslug_player_input_taps
taps[#taps+1]=program:install_read_tap(0x10e7e2,0x10e7e3,"input_latch",function(a,d,m)
    if suppress or open then return end
    local pc=cpu.state["PC"].value
    if pc<0x09f108 or pc>0x09f10c then return end
    -- Reading 0x10E7E2 from here re-enters this tap, so suppress first.
    suppress=true
    local overrides=string.format("%x:%x",program:read_u32(0x10e7e2),program:read_u32(0x10e7e6))
    suppress=false
    if overrides~="0:0" then
        if override_taken>=override_limit then return end
        override_taken=override_taken+1
    else
        if latch_taken>=latch_limit then return end
        latch_seen=latch_seen+1
        if latch_seen%latch_every~=0 then return end
        latch_taken=latch_taken+1
    end
    suppress=true
    open={kind="latch",sp=cpu.state["SP"].value,arg=overrides,foreign={},vectors={},before=full_work_ram()}
    suppress=false
end)
taps[#taps+1]=program:install_write_tap(0x10c32e,0x10c32f,"input_count",function(a,d,m)
    if suppress or open or count_taken>=count_limit then return end
    local pc=cpu.state["PC"].value
    if pc<0x0906aa or pc>0x0906ae then return end
    count_seen=count_seen+1
    if count_seen%count_every~=0 then return end
    count_taken=count_taken+1
    suppress=true
    open={kind="count",sp=cpu.state["SP"].value,arg=string.format("%x",cpu.state["A6"].value),foreign={},vectors={},before=full_work_ram()}
    suppress=false
end)
taps[#taps+1]=program:install_read_tap(0x10e000,0x10ffff,"input_exit",function(a,d,m)
    if suppress or not open or a~=open.sp then return end
    local q=cpu.state["PC"].value
    if open.kind=="latch" then
        if q<0x09f190 or q>0x09f194 then return end
    elseif q<0x0906d4 or q>0x0906d8 then return end
    suppress=true
    local after=full_work_ram()
    suppress=false
    index=index+1
    print(string.format("REFERENCE_PLAYER_INPUT %d %s %08x %s %s %s %s",index,open.kind,open.sp,open.arg,
        list(open.vectors),list(open.foreign),open.before.." "..after))
    open=nil
end)
taps[#taps+1]=program:install_write_tap(0x100000,0x10ffff,"input_foreign",function(a,d,m)
    if suppress or not open then return end
    local q=cpu.state["PC"].value
    if in_routine(q) then return end
    if (m & 0xff00)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a,q) end
    if (m & 0x00ff)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a+1,q) end
end)
taps[#taps+1]=program:install_read_tap(0x000060,0x00007f,"input_vector",function(address,data,mask)
    if suppress or not open or (address & 2)~=0 then return end
    open.vectors[#open.vectors+1]=string.format("%02x",address)
end)
