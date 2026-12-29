-- Disposable reference: sample complete VBlank interrupts (handler P1 0x000EDE..0x000F53) during the
-- silent attract sequence or a Mission 1 replay. Each sample opens at the handler's 0x3C000C
-- acknowledge (game running) and closes at its final 0x3C0000 restore. It records complete work RAM
-- at both points, the interrupted D2/D5 and SP, the palette bank, every register word write to
-- 0x3C0000..0x3C000F and 0x2FFFF0 with PC (0x3C0002 writes also carry the logical VRAM address),
-- palette RAM writes, watchdog and sound traffic, the 0x3C0006 read at 0x000F28, nested timer
-- interrupts with the phase they arrived in, and work-RAM bytes written by BIOS PCs.
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local every=tonumber(os.getenv("MSLUG_IRQ_EVERY") or "37")
local shimmer_every=tonumber(os.getenv("MSLUG_IRQ_SHIMMER_EVERY") or "5")
local limit=tonumber(os.getenv("MSLUG_IRQ_LIMIT") or "60")
local suppress=false
local open=nil
local seen=0
local shimmer_seen=0
local taken=0
local lspc_addr=0
local lspc_mod=1
local bank=0
local function full_work_ram()
    local bytes={}
    for i=0,65535 do bytes[#bytes+1]=string.format("%02x",program:read_u8(0x100000+i)) end
    return table.concat(bytes)
end
local function add(key,value) open[key][#open[key]+1]=value end
local function pc() return cpu.state["PC"].value end
local bios_tap=nil
local function close_bios_tap()
    if bios_tap then bios_tap:remove() bios_tap=nil end
end
local function list(t) return #t>0 and table.concat(t,";") or "-" end
_G.mslug_irq_vblank_taps={}
local taps=_G.mslug_irq_vblank_taps
local function reg_write(address,data,mask)
    if suppress then return end
    local value=data & 0xffff
    local logical="x"
    if address==0x3c0002 then
        logical=string.format("%04x",lspc_addr)
        lspc_addr=(lspc_addr+lspc_mod) & 0xffff
    elseif address==0x3c0000 then
        lspc_addr=value
    elseif address==0x3c0004 then
        lspc_mod=value
    end
    if not open then return end
    if mask~=0xffff then add("other",string.format("X%06x:%04x:%x",address,mask,pc())) return end
    add("regs",string.format("%06x:%04x:%x:%s",address,value,pc(),logical))
end
taps[#taps+1]=program:install_write_tap(0x3c0000,0x3c000f,"irq_lspc",function(address,data,mask)
    if suppress then return end
    local p=pc()
    if address==0x3c000c and not open and (data & 0xffff)==4 and p>=0x0ede and p<=0x0ee6 then
        suppress=true
        local running=(program:read_u8(0x10fd80) & 0x80)~=0
        local callback=program:read_u32(0x100006)
        suppress=false
        if not running or taken>=limit then return end
        seen=seen+1
        local take
        if callback==0x0537ec then
            shimmer_seen=shimmer_seen+1
            take=shimmer_seen%shimmer_every==0
        else
            take=seen%every==0
        end
        if not take then return end
        suppress=true
        open={regs={},palette={},other={},watchdog={},sound_read={},sound_write={},bios={},timers={},mode="-",
            phase="c",head=string.format("%08x %08x %d %08x",cpu.state["D2"].value,cpu.state["D5"].value,bank,
                cpu.state["SP"].value),before=full_work_ram()}
        suppress=false
        bios_tap=program:install_write_tap(0x100000,0x10ffff,"irq_bios_ram",function(a,d,m)
            if suppress or not open then return end
            local q=pc()
            if q<0xc00000 or q>0xc1ffff then return end
            if (m & 0xff00)~=0 then add("bios",string.format("%06x:%02x",a,(d>>8) & 0xff)) end
            if (m & 0x00ff)~=0 then add("bios",string.format("%06x:%02x",a+1,d & 0xff)) end
        end)
    end
    reg_write(address,data,mask)
    if open and address==0x3c0000 and open.phase=="i" and p>=0x0f48 and p<=0x0f4e then
        close_bios_tap()
        suppress=true
        local after=full_work_ram()
        suppress=false
        taken=taken+1
        print(string.format("REFERENCE_IRQ_VBLANK %d %s %s %s %s %s %s %s %s %s %s %s %s",seen,open.head,open.mode,
            list(open.timers),list(open.regs),list(open.palette),list(open.other),list(open.watchdog),
            list(open.sound_read),list(open.sound_write),list(open.bios),open.before,after))
        open=nil
    end
end)
taps[#taps+1]=program:install_write_tap(0x2ffff0,0x2ffff1,"irq_bank",function(address,data,mask)
    if suppress or not open then return end
    add("regs",string.format("%06x:%04x:%x:x",address,data & 0xffff,pc()))
end)
taps[#taps+1]=program:install_read_tap(0x3c0006,0x3c0007,"irq_mode",function(address,data,mask)
    if suppress or not open then return end
    local p=pc()
    if p>=0x0f28 and p<=0x0f2e then open.mode=string.format("%04x",data & 0xffff) end
end)
taps[#taps+1]=program:install_write_tap(0x3a000e,0x3a001f,"irq_palette_bank",function(address,data,mask)
    if suppress or (mask & 0x00ff)==0 then return end
    -- Project convention (mame_subroutine_runner.lua): 0x3A000F selects bank 0, 0x3A001F bank 1.
    if address==0x3a000e then bank=0 elseif address==0x3a001e then bank=1 end
    if open then add("other",string.format("S%06x:%x",address,pc())) end
end)
taps[#taps+1]=program:install_write_tap(0x400000,0x401fff,"irq_palette_ram",function(address,data,mask)
    if suppress or not open then return end
    if mask~=0xffff then add("other",string.format("P%06x:%04x",address,mask)) return end
    add("palette",string.format("%d:%d:%d",bank,(address-0x400000)//2,data & 0xffff))
end)
taps[#taps+1]=program:install_write_tap(0x300000,0x300001,"irq_watchdog",function(address,data,mask)
    if not suppress and open then add("watchdog",string.format("%x",pc())) end
end)
taps[#taps+1]=program:install_read_tap(0x320000,0x320001,"irq_sound_read",function(address,data,mask)
    if not suppress and open then add("sound_read",string.format("%02x:%x",(data>>8) & 0xff,pc())) end
end)
taps[#taps+1]=program:install_write_tap(0x320000,0x320001,"irq_sound_write",function(address,data,mask)
    if not suppress and open then add("sound_write",string.format("%02x:%x",(data>>8) & 0xff,pc())) end
end)
taps[#taps+1]=program:install_read_tap(0x000060,0x00007f,"irq_vector",function(address,data,mask)
    if suppress or not open or (address & 2)~=0 then return end
    if address==0x68 then add("timers",open.phase) else add("other",string.format("V%02x",address)) end
end)
taps[#taps+1]=program:install_read_tap(0x10008a,0x10008b,"irq_tick_entry",function(address,data,mask)
    if suppress or not open then return end
    local p=pc()
    if p>=0x1450 and p<=0x1456 and (mask & 0xff00)~=0 then open.phase="t" end
end)
taps[#taps+1]=program:install_write_tap(0x10008c,0x10008d,"irq_tick_exit",function(address,data,mask)
    if suppress or not open then return end
    local p=pc()
    if p>=0x14de and p<=0x14e4 then open.phase="i" end
end)
