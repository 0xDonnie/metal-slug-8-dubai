-- Disposable reference: sample the Mission 1 raster shimmer callbacks.
-- VBlank user callback P1 0x0537EC: entry at its read of 0x100001 (PC 0x0537F0, D2 still the
-- interrupted value), exit at the following VBlank tick entry (0x10008A read at 0x001450).
-- Timer callback P1 0x053A9E: entry at its read of 0x105BE8 (PC 0x053AA2), exit at the handler's
-- 0x3C0004 write (PC 0x000F88). Each sample records complete work RAM at both points, every
-- word write to 0x3C0000..0x3C000F with its PC, and work-RAM writes from PCs outside the callback.
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local every=tonumber(os.getenv("MSLUG_RASTER_EVERY") or "13")
-- The timer callback runs about every four lines, so it is sampled more sparsely; each call that
-- will exhaust the line budget (< 4 left) is also taken, up to expired_limit, to cover that path.
local timer_every=tonumber(os.getenv("MSLUG_RASTER_TIMER_EVERY") or "701")
local expired_limit=tonumber(os.getenv("MSLUG_RASTER_EXPIRED_LIMIT") or "10")
local expired_taken=0
local limit=tonumber(os.getenv("MSLUG_RASTER_LIMIT") or "40")
local suppress=false
local open=nil
local seen={vblank=0,timer=0}
local taken={vblank=0,timer=0}
local ranges={vblank={0x0537ec,0x053a8d},timer={0x053a9e,0x053b61}}
local foreign_tap=nil
local function full_work_ram()
    local bytes={}
    for i=0,65535 do bytes[#bytes+1]=string.format("%02x",program:read_u8(0x100000+i)) end
    return table.concat(bytes)
end
local function inside(pc)
    local r=ranges[open.kind]
    return pc>=r[1] and pc<=r[2]
end
local function close_foreign()
    if foreign_tap then foreign_tap:remove() foreign_tap=nil end
end
local function start(kind)
    seen[kind]=seen[kind]+1
    if taken[kind]>=limit then return end
    if kind=="timer" then
        suppress=true
        local expiring=program:read_u16(0x105be8)<4
        suppress=false
        if expiring and expired_taken<expired_limit then
            expired_taken=expired_taken+1
        elseif seen[kind]%timer_every~=0 then return end
    elseif seen[kind]%every~=0 then return end
    suppress=true
    open={kind=kind,d2=cpu.state["D2"].value,sp=cpu.state["SP"].value,writes={},foreign={},before=full_work_ram()}
    suppress=false
    foreign_tap=program:install_write_tap(0x100000,0x10ffff,"raster_foreign_ram",function(address,data,mask)
        if suppress or not open then return end
        local pc=cpu.state["PC"].value
        if inside(pc) then return end
        if (mask & 0xff00)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",address,pc) end
        if (mask & 0x00ff)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",address+1,pc) end
    end)
end
local function finish()
    close_foreign()
    suppress=true
    local after=full_work_ram()
    suppress=false
    taken[open.kind]=taken[open.kind]+1
    local function list(t) return #t>0 and table.concat(t,";") or "-" end
    print(string.format("REFERENCE_RASTER %s %d %08x %08x %s %s %s %s",open.kind,seen[open.kind],open.d2,open.sp,
        list(open.writes),list(open.foreign),open.before,after))
    open=nil
end
_G.mslug_raster_taps={}
local taps=_G.mslug_raster_taps
taps[#taps+1]=program:install_write_tap(0x3c0000,0x3c000f,"raster_lspc",function(address,data,mask)
    if suppress or not open then return end
    if mask~=0xffff then open.writes[#open.writes+1]=string.format("x%06x:%04x",address,mask) return end
    open.writes[#open.writes+1]=string.format("%06x:%04x:%x",address,data & 0xffff,cpu.state["PC"].value)
end)
taps[#taps+1]=program:install_read_tap(0x100000,0x100001,"raster_vblank_entry",function(address,data,mask)
    if suppress or open then return end
    local pc=cpu.state["PC"].value
    if pc<0x0537f0 or pc>0x0537f4 or (mask & 0x00ff)==0 then return end
    start("vblank")
end)
taps[#taps+1]=program:install_read_tap(0x10008a,0x10008b,"raster_vblank_exit",function(address,data,mask)
    if suppress or not open or open.kind~="vblank" then return end
    local pc=cpu.state["PC"].value
    if pc<0x1450 or pc>0x1456 or (mask & 0xff00)==0 then return end
    finish()
end)
taps[#taps+1]=program:install_read_tap(0x105be8,0x105be9,"raster_timer_entry",function(address,data,mask)
    if suppress or open then return end
    local pc=cpu.state["PC"].value
    if pc<0x053aa2 or pc>0x053aa6 then return end
    start("timer")
end)
taps[#taps+1]=program:install_write_tap(0x3c0004,0x3c0005,"raster_timer_exit",function(address,data,mask)
    if suppress or not open or open.kind~="timer" then return end
    local pc=cpu.state["PC"].value
    if pc<0x000f88 or pc>0x000f90 then return end
    finish()
end)
