-- Disposable reference: sample the dynamic terrain slot tick P1 0x0989BC..0x0989E1 and attach/update
-- P1 0x0989E2..0x098A75 (both ending in refresh_motion 0x002EDA) during the silent attract sequence
-- or a Mission 1 replay.
--   tick:   opens at the first slot's +0x2A read at 0x0989C0, closes when its rts reads [SP].
--   attach: opens at the slot +0x26 write (0x098A1C attach, 0x098A50 update; write taps fire before the
--           write commits) recording A0, A6, D0, D1; the attach path has already stored the slot index
--           in actor +0x68, so the before image restores it to 0xFF. Closes when refresh's rts reads [SP].
-- All taps are installed once and gated by state (tap changes inside callbacks crashed MAME 0.273).
-- MAME 0.273 runs an -autoboot_script twice; a second copy would replace the tap table, leaving the
-- first copy's taps to be garbage-collected mid-run (and both copies sampling with separate state).
if _G.mslug_dynslot_loaded then return end
_G.mslug_dynslot_loaded=true
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local tick_every=tonumber(os.getenv("MSLUG_DYNSLOT_TICK_EVERY") or "53")
local tick_limit=tonumber(os.getenv("MSLUG_DYNSLOT_TICK_LIMIT") or "30")
local attach_every=tonumber(os.getenv("MSLUG_DYNSLOT_ATTACH_EVERY") or "7")
local attach_limit=tonumber(os.getenv("MSLUG_DYNSLOT_ATTACH_LIMIT") or "50")
local ranges={{0x0989bc,0x098a75},{0x002eda,0x002f45}}
local suppress=false
local open=nil
local tick_seen,tick_taken,attach_seen,attach_taken,index=0,0,0,0,0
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
_G.mslug_dynslot_taps={}
local taps=_G.mslug_dynslot_taps
taps[#taps+1]=program:install_read_tap(0x10c3e0,0x10c3e1,"dynslot_tick",function(a,d,m)
    if suppress or open or tick_taken>=tick_limit then return end
    local pc=cpu.state["PC"].value
    if pc<0x0989c0 or pc>0x0989c4 then return end
    tick_seen=tick_seen+1
    if tick_seen%tick_every~=0 then return end
    tick_taken=tick_taken+1
    suppress=true
    open={kind="tick",sp=cpu.state["SP"].value,args="0:0:0:0",foreign={},vectors={},before=full_work_ram()}
    suppress=false
end)
taps[#taps+1]=program:install_write_tap(0x10c3b6,0x10c515,"dynslot_attach",function(a,d,m)
    if suppress or open or attach_taken>=attach_limit then return end
    local pc=cpu.state["PC"].value
    local attach=pc>=0x098a1c and pc<=0x098a20
    if not attach and (pc<0x098a50 or pc>0x098a54) then return end
    if a~=cpu.state["A4"].value+0x26 then return end
    -- Attaches are rare: take every one; updates every Nth.
    if not attach then
        attach_seen=attach_seen+1
        if attach_seen%attach_every~=0 then return end
    end
    attach_taken=attach_taken+1
    local a6=cpu.state["A6"].value
    suppress=true
    local before=full_work_ram()
    suppress=false
    if attach then
        local o=(a6+0x68-0x100000)*2
        before=before:sub(1,o).."ff"..before:sub(o+3)
    end
    open={kind=attach and "attach" or "update",sp=cpu.state["SP"].value,
          args=string.format("%x:%x:%x:%x",a6,cpu.state["A0"].value,cpu.state["D0"].value & 0xffff,cpu.state["D1"].value & 0xffff),
          foreign={},vectors={},before=before}
end)
taps[#taps+1]=program:install_read_tap(0x10e000,0x10ffff,"dynslot_exit",function(a,d,m)
    if suppress or not open or a~=open.sp then return end
    local q=cpu.state["PC"].value
    if open.kind=="tick" then
        if q<0x0989e0 or q>0x0989e4 then return end
    elseif not ((q>=0x002f32 and q<=0x002f36) or (q>=0x002f44 and q<=0x002f48)) then return end
    suppress=true
    local after=full_work_ram()
    suppress=false
    index=index+1
    print(string.format("REFERENCE_DYNSLOT %d %s %08x %s %s %s %s",index,open.kind,open.sp,open.args,
        list(open.vectors),list(open.foreign),open.before.." "..after))
    open=nil
end)
taps[#taps+1]=program:install_write_tap(0x100000,0x10ffff,"dynslot_foreign",function(a,d,m)
    if suppress or not open then return end
    local q=cpu.state["PC"].value
    if in_routine(q) then return end
    if (m & 0xff00)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a,q) end
    if (m & 0x00ff)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a+1,q) end
end)
taps[#taps+1]=program:install_read_tap(0x000060,0x00007f,"dynslot_vector",function(address,data,mask)
    if suppress or not open or (address & 2)~=0 then return end
    open.vectors[#open.vectors+1]=string.format("%02x",address)
end)
