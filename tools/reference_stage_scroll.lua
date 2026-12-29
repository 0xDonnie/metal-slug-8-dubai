-- Disposable reference: sample the four-layer scroll streaming routine P1 0x09B3C6..0x09B3F7
-- (calling 0x096F36 per layer, with 0x0966F4 and 0x096C62..0x096E7B) during the silent attract
-- sequence or a Mission 1 replay. A sample opens at the first layer's +0x2C read inside 0x096F36
-- (return address 0x09B3D2 at SP) and closes when the routine's own return slot (SP + 4) is read
-- by its rts. It records complete work RAM at both points, hardware writes (0x3C0000..0x3C000F
-- words, watchdog bytes) with PC, interrupt-vector fetches, and work-RAM writes from other PCs.
-- MAME 0.273 runs an -autoboot_script twice; a second copy would replace the tap table, leaving the
-- first copy's taps to be garbage-collected mid-run (and both copies sampling with separate state).
if _G.mslug_stage_scroll_loaded then return end
_G.mslug_stage_scroll_loaded=true
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local every=tonumber(os.getenv("MSLUG_SCROLL_EVERY") or "3")
local idle_every=tonumber(os.getenv("MSLUG_SCROLL_IDLE_EVERY") or "499")
local limit=tonumber(os.getenv("MSLUG_SCROLL_LIMIT") or "60")
local layers={0x10c538,0x10d5be,0x10e644,0x10e6ca}
local ranges={{0x09b3c6,0x09b3f7},{0x096f36,0x09701b},{0x0966f4,0x09679f},{0x096c62,0x096e7b}}
local suppress=false
local open=nil
local active_seen=0
local idle_seen=0
local taken=0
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
local function s16(v) v=v & 0xffff if v>=0x8000 then return v-0x10000 end return v end
-- Whether any layer's window will move this call (cheap pre-check to pick samples).
local function predicted_active()
    for _,layer in ipairs(layers) do
        if program:read_u32(layer+0x2c)~=0 then
            local x=(s16(((0xffc00000-program:read_u32(layer+0x14)) & 0xffffffff)>>16)>>4) & 0xffff
            if x~=program:read_u16(layer+0x34) then return true end
            if (program:read_u8(layer+0x80) & 4)~=0 then
                local y=(s16(((0x00800000-program:read_u32(layer+0x18)) & 0xffffffff)>>16)>>4) & 0xffff
                if y~=program:read_u16(layer+0x36) then return true end
            end
        end
    end
    return false
end
local exit_tap=nil
local foreign_tap=nil
local function close()
    if exit_tap then exit_tap:remove() exit_tap=nil end
    if foreign_tap then foreign_tap:remove() foreign_tap=nil end
end
_G.mslug_stage_scroll_taps={}
local taps=_G.mslug_stage_scroll_taps
taps[#taps+1]=program:install_read_tap(0x10c564,0x10c565,"scroll_entry",function(address,data,mask)
    if suppress or open or taken>=limit then return end
    local pc=cpu.state["PC"].value
    if pc<0x096f36 or pc>0x096f3c then return end
    local sp=cpu.state["SP"].value
    suppress=true
    local ret=program:read_u32(sp)
    local active=ret==0x09b3d2 and predicted_active()
    suppress=false
    if ret~=0x09b3d2 then return end
    local take
    if active then active_seen=active_seen+1 take=active_seen%every==0
    else idle_seen=idle_seen+1 take=idle_seen%idle_every==0 end
    if not take then return end
    suppress=true
    open={sp=sp,writes={},foreign={},vectors={},active=active,before=full_work_ram()}
    suppress=false
    local slot=sp+4
    exit_tap=program:install_read_tap(slot,slot+3,"scroll_exit",function(a,d,m)
        if suppress or not open then return end
        close()
        suppress=true
        local after=full_work_ram()
        suppress=false
        taken=taken+1
        print(string.format("REFERENCE_STAGE_SCROLL %d %08x %s %s %s %s %s",taken,open.sp,open.active and 1 or 0,
            list(open.writes),list(open.vectors),list(open.foreign),open.before.." "..after))
        open=nil
    end)
    foreign_tap=program:install_write_tap(0x100000,0x10ffff,"scroll_foreign",function(a,d,m)
        if suppress or not open then return end
        local q=cpu.state["PC"].value
        if in_routine(q) then return end
        if (m & 0xff00)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a,q) end
        if (m & 0x00ff)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a+1,q) end
    end)
end)
taps[#taps+1]=program:install_write_tap(0x3c0000,0x3c000f,"scroll_lspc",function(address,data,mask)
    if suppress or not open then return end
    open.writes[#open.writes+1]=string.format("%06x:%04x:%04x:%x",address,data & 0xffff,mask,cpu.state["PC"].value)
end)
taps[#taps+1]=program:install_write_tap(0x300000,0x300001,"scroll_watchdog",function(address,data,mask)
    if suppress or not open then return end
    open.writes[#open.writes+1]=string.format("300001:%04x:%04x:%x",data & 0xff,mask,cpu.state["PC"].value)
end)
taps[#taps+1]=program:install_read_tap(0x000060,0x00007f,"scroll_vector",function(address,data,mask)
    if suppress or not open or (address & 2)~=0 then return end
    open.vectors[#open.vectors+1]=string.format("%02x",address)
end)
