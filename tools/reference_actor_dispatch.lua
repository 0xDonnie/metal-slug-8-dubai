-- Disposable reference: sample frame-loop dispatches of actors whose handlers have native translations
-- (MSLUG_DISPATCH_HANDLERS, a comma-separated hex list) during the silent attract sequence or a Mission 1
-- replay. A sample opens when the frame loop reads the handler at 0x00246E (records A6) and closes when
-- control is back at 0x002472 and reads A6+8 (records the resume A6). The BIOS byte 0xD00046 read by
-- sound requests and the MVS credit bytes 0xD00034/0xD00035 (backup RAM) are recorded as six hex digits. Interrupt-owned writes are those made while the status register's interrupt mask
-- is raised (the frame loop runs at mask 0; the vblank and timer handlers, including the BIOS vblank handler and
-- nested timer interrupts, run at mask 1..2).
if _G.mslug_actor_dispatch_loaded then return end
_G.mslug_actor_dispatch_loaded=true
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local every=tonumber(os.getenv("MSLUG_DISPATCH_EVERY") or "97")
local limit=tonumber(os.getenv("MSLUG_DISPATCH_LIMIT") or "30")
local special_limit=tonumber(os.getenv("MSLUG_DISPATCH_SPECIAL_LIMIT") or "50")
local skip=tonumber(os.getenv("MSLUG_DISPATCH_SKIP") or "0")
local function hex_set(text)
    local set={}
    for item in string.gmatch(text or "","[^,]+") do set[tonumber(item,16)]=true end
    return set
end
local handlers=hex_set(assert(os.getenv("MSLUG_DISPATCH_HANDLERS"),"MSLUG_DISPATCH_HANDLERS is required"))
local entries=hex_set(os.getenv("MSLUG_DISPATCH_ENTRIES"))
local word_offset,word_min=nil,nil
do
    local o,v=string.match(os.getenv("MSLUG_DISPATCH_WORD") or "","^(%x+):(%x+)$")
    if o then word_offset,word_min=tonumber(o,16),tonumber(v,16) end
end
local suppress=false
local open=nil
local function in_interrupt() return ((cpu.state["SR"].value >> 8) & 7) ~= 0 end
local seen,taken,special_taken,index,considered=0,0,0,0,0
local function full_work_ram()
    local bytes={}
    for i=0,65535 do bytes[#bytes+1]=string.format("%02x",program:read_u8(0x100000+i)) end
    return table.concat(bytes)
end
local function list(t) return #t>0 and table.concat(t,";") or "-" end
-- A dispatch is "special" (always taken up to the special limit) when its handler is listed in
-- MSLUG_DISPATCH_ENTRIES, or when the word at A6+offset is at least a value (MSLUG_DISPATCH_WORD="6e:d0").
local function special(a6,handler)
    if entries[handler] then return true end
    if word_offset and program:read_u16(a6+word_offset)>=word_min then return true end
    return false
end
_G.mslug_actor_dispatch_taps={}
local taps=_G.mslug_actor_dispatch_taps
taps[#taps+1]=program:install_read_tap(0x100000,0x10ffff,"dispatch_ram",function(a,d,m)
    if suppress then return end
    local q=cpu.state["PC"].value
    if open then
        if in_interrupt() then return end
        if q<0x002472 or q>0x002476 then return end
        local a6=cpu.state["A6"].value
        if a~=a6+8 then return end
        suppress=true
        local after=full_work_ram()
        if os.getenv("MSLUG_CAPTURE_ROOT_RENDER")=="1" and program:read_u32(a6+8)==0x1010a4 then
            _G.mslug_force_root_render=true
        end
        suppress=false
        index=index+1
        print(string.format("REFERENCE_ACTOR_DISPATCH %d %08x %08x %06x %08x %d %s %s %s %s %s",index,open.sp,open.a6,open.handler,a6,
            open.special and 1 or 0,open.bios,list(open.writes),list(open.vectors),list(open.foreign),open.before.." "..after))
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
        considered=considered+1
        if considered>skip then
            is_special=special(a6,handler)
            if is_special then
                if special_taken<special_limit then special_taken=special_taken+1 take=true end
            else
                seen=seen+1
                if seen%every==0 and taken<limit then taken=taken+1 take=true end
            end
        end
    end
    if take then
        open={bios=string.format("%02x%02x%02x",program:read_u8(0xd00046),program:read_u8(0xd00034),program:read_u8(0xd00035)),sp=cpu.state["SP"].value,a6=a6,handler=handler,special=is_special,writes={},foreign={},vectors={},before=full_work_ram()}
    end
    suppress=false
end)
taps[#taps+1]=program:install_write_tap(0x100000,0x10ffff,"dispatch_foreign",function(a,d,m)
    if suppress or not open or not in_interrupt() then return end
    local q=cpu.state["PC"].value
    if (m & 0xff00)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a,q) end
    if (m & 0x00ff)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a+1,q) end
end)
taps[#taps+1]=program:install_write_tap(0x3c0000,0x3c000f,"dispatch_lspc",function(address,data,mask)
    if suppress or not open then return end
    open.writes[#open.writes+1]=string.format("%06x:%04x:%04x:%s",address,data & 0xffff,mask,in_interrupt() and "i" or "m")
end)
taps[#taps+1]=program:install_read_tap(0x000060,0x00007f,"dispatch_vector",function(address,data,mask)
    if suppress or not open or (address & 2)~=0 then return end
    open.vectors[#open.vectors+1]=string.format("%02x",address)
end)
