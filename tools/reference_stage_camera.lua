-- Disposable reference: sample the stage camera tick P1 0x09B228 up to the 0x10F000 checks at
-- 0x09B382 (follow 0x09AE3C with path helpers 0x09AFE6/0x09B052, per-layer parallax via 0x096AEA
-- and 0x002F4A/0x002EDA, shake decay 0x09B146) during the silent attract sequence or a Mission 1
-- replay. A sample opens at the +0x675C read at 0x09B22E (recording D0, D1, SP and complete work
-- RAM) and closes at the 0x10F000 read at 0x09B382. Work-RAM writes from other PCs (interrupts)
-- and interrupt-vector fetches are recorded so the checker can exclude them.
-- MAME 0.273 runs an -autoboot_script twice; a second copy would replace the tap table, leaving the
-- first copy's taps to be garbage-collected mid-run (and both copies sampling with separate state).
if _G.mslug_stage_camera_loaded then return end
_G.mslug_stage_camera_loaded=true
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local every=tonumber(os.getenv("MSLUG_CAMERA_EVERY") or "7")
local special_every=tonumber(os.getenv("MSLUG_CAMERA_SPECIAL_EVERY") or "2")
local limit=tonumber(os.getenv("MSLUG_CAMERA_LIMIT") or "80")
local ranges={{0x09ae3c,0x09b17f},{0x09b228,0x09b381},{0x096aea,0x096b11},{0x002eda,0x002f59}}
local suppress=false
local open=nil
local seen,special_seen,taken=0,0,0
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
-- Shake, auto-scroll, layer overrides or an active progress limit make a call worth sampling more often.
local function special()
    if program:read_u32(0x10e7d2)~=0 or program:read_u8(0x10e75c)~=0 then return true end
    if program:read_u32(0x10e758)~=0 or program:read_u32(0x10e7be)~=0xffffffff then return true end
    return false
end
_G.mslug_stage_camera_taps={}
local taps=_G.mslug_stage_camera_taps
taps[#taps+1]=program:install_read_tap(0x10e75c,0x10e75d,"camera_entry",function(address,data,mask)
    if suppress or open or taken>=limit then return end
    local pc=cpu.state["PC"].value
    if pc<0x09b22e or pc>0x09b236 then return end
    suppress=true
    local is_special=special()
    suppress=false
    local take
    if is_special then special_seen=special_seen+1 take=special_seen%special_every==0
    else seen=seen+1 take=seen%every==0 end
    if not take then return end
    suppress=true
    open={sp=cpu.state["SP"].value,d0=cpu.state["D0"].value,d1=cpu.state["D1"].value,foreign={},vectors={},
          special=is_special,before=full_work_ram()}
    suppress=false
end)
-- Installed once and gated by `open`: installing or removing taps inside tap callbacks
-- intermittently crashed MAME 0.273.
taps[#taps+1]=program:install_write_tap(0x100000,0x10ffff,"camera_foreign",function(a,d,m)
    if suppress or not open then return end
    local q=cpu.state["PC"].value
    if in_routine(q) then return end
    if (m & 0xff00)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a,q) end
    if (m & 0x00ff)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a+1,q) end
end)
taps[#taps+1]=program:install_read_tap(0x10f000,0x10f001,"camera_exit",function(address,data,mask)
    if suppress or not open then return end
    local pc=cpu.state["PC"].value
    if pc<0x09b382 or pc>0x09b38a then return end
    suppress=true
    local after=full_work_ram()
    suppress=false
    taken=taken+1
    print(string.format("REFERENCE_STAGE_CAMERA %d %08x %08x %08x %s %s %s %s",taken,open.sp,open.d0,open.d1,
        open.special and 1 or 0,list(open.vectors),list(open.foreign),open.before.." "..after))
    open=nil
end)
taps[#taps+1]=program:install_read_tap(0x000060,0x00007f,"camera_vector",function(address,data,mask)
    if suppress or not open or (address & 2)~=0 then return end
    open.vectors[#open.vectors+1]=string.format("%02x",address)
end)
