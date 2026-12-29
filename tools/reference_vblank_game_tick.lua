-- Disposable reference: sample complete VBlank game ticks (P1 0x001450..0x0014E5) during the
-- silent attract sequence or a Mission 1 replay. Each sample records complete work RAM at entry and at the final
-- 0x10008C clear, D5 at entry, the selected palette bank, logical LSPC VRAM writes, palette RAM
-- writes, sound-port reads/writes, watchdog writes and interrupt-vector fetches inside the window.
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local every=tonumber(os.getenv("MSLUG_VBLANK_TICK_EVERY") or "37")
local limit=tonumber(os.getenv("MSLUG_VBLANK_TICK_LIMIT") or "60")
local suppress=false
local running=false
local ticks=0
local samples=0
local lspc_addr=0
local lspc_mod=1
local bank=0
local sample={}
-- When set, sample only ticks entered with a non-empty deferred-continuation queue.
local queued_only=os.getenv("MSLUG_VBLANK_TICK_QUEUED")=="1"
-- Controlled mode: after this many ticks, at the first tick that will flush a staged sprite buffer,
-- write two deferred-continuation entries whose continuation is the bare RTS at P1 0x0019E2.
local inject_after=tonumber(os.getenv("MSLUG_VBLANK_TICK_INJECT") or "")
local injected=false
local function try_inject()
    if not inject_after or injected or ticks<inject_after then return false end
    local flag=program:read_u8(0x106656)
    local buffer=(flag & 0x80)~=0 and 0x106658 or 0x107c2e
    local counter=program:read_u8(0x10008a)
    if counter<1 or counter==0xff or program:read_u8(buffer+0x15d4)==0 or
        (program:read_u8(0x10008c) & 0x80)~=0 or program:read_u32(0x101092)~=0x101092 then return false end
    for k=1,2 do
        local base=0x101092-0x40*k
        for r=0,12 do program:write_u32(base+4*r,0x01010101*k+r) end
        -- The drain stores the advanced pointer through (-$6F6E,A5) with A5 restored from the
        -- entry, so the saved A5 must be the game's 0x108000 base, as real enqueues save it.
        program:write_u32(base+4*13,0x108000)
        program:write_u32(base+0x38,0x100000+0x100*k)
        program:write_u32(base+0x3c,0x0019e2)
    end
    program:write_u32(0x101092,0x101092-0x80)
    injected=true
    print(string.format("REFERENCE_VBLANK_INJECT %d",ticks))
    return true
end
local function full_work_ram()
    local bytes={}
    for i=0,65535 do bytes[#bytes+1]=string.format("%02x",program:read_u8(0x100000+i)) end
    return table.concat(bytes)
end
local function add(key,value) sample[key][#sample[key]+1]=value end
-- PCs of the tick (0x001450) and its callees; other writers inside the window are nested interrupts.
local tick_ranges={{0x001450,0x0014e5},{0x0845ae,0x085e2d},{0x07f9c4,0x0808df},{0x09ac50,0x09ac81},
    {0x097058,0x09745d},{0x002704,0x00274b}}
local function tick_pc(pc)
    for _,r in ipairs(tick_ranges) do if pc>=r[1] and pc<=r[2] then return true end end
    return false
end
_G.mslug_vblank_tick_taps={}
local taps=_G.mslug_vblank_tick_taps
taps[#taps+1]=program:install_write_tap(0x3c0000,0x3c0001,"vblank_lspc_addr",function(address,data,mask)
    if not suppress then lspc_addr=data & 0xffff end
end)
taps[#taps+1]=program:install_write_tap(0x3c0002,0x3c0003,"vblank_lspc_data",function(address,data,mask)
    if suppress then return end
    if running then add("lspc",string.format("%04x:%04x:%x",lspc_addr,data & 0xffff,cpu.state["PC"].value)) end
    lspc_addr=(lspc_addr+lspc_mod) & 0xffff
end)
taps[#taps+1]=program:install_write_tap(0x3c0004,0x3c0005,"vblank_lspc_mod",function(address,data,mask)
    if not suppress then lspc_mod=data & 0xffff end
end)
taps[#taps+1]=program:install_write_tap(0x3a000e,0x3a001f,"vblank_palette_bank",function(address,data,mask)
    if suppress or (mask & 0x00ff)==0 then return end
    -- Project convention (mame_subroutine_runner.lua): 0x3A000F selects bank 0, 0x3A001F bank 1.
    if address==0x3a000e then bank=0 elseif address==0x3a001e then bank=1 end
    if running then add("other",string.format("S%06x",address)) end
end)
taps[#taps+1]=program:install_write_tap(0x400000,0x401fff,"vblank_palette_ram",function(address,data,mask)
    if suppress or not running then return end
    if mask~=0xffff then add("other",string.format("P%06x:%04x",address,mask)) return end
    add("palette",string.format("%d:%d:%d",bank,(address-0x400000)//2,data & 0xffff))
end)
taps[#taps+1]=program:install_write_tap(0x300000,0x300001,"vblank_watchdog",function(address,data,mask)
    if not suppress and running then sample.watchdog=sample.watchdog+1 end
end)
taps[#taps+1]=program:install_read_tap(0x320000,0x320001,"vblank_sound_read",function(address,data,mask)
    if not suppress and running then add("sound_read",string.format("%02x",(data>>8) & 0xff)) end
end)
taps[#taps+1]=program:install_write_tap(0x320000,0x320001,"vblank_sound_write",function(address,data,mask)
    if not suppress and running then add("sound_write",string.format("%02x",(data>>8) & 0xff)) end
end)
taps[#taps+1]=program:install_read_tap(0x000060,0x00007f,"vblank_irq_vector",function(address,data,mask)
    if not suppress and running and (mask & 0xffff)==0xffff and (address & 2)==0 then
        sample.irqs=sample.irqs+1
        add("other",string.format("V%02x",address))
    end
end)
-- Installed only while a sample is open: a permanent tap on all work RAM is too slow for replays.
local foreign_tap=nil
local function foreign_write(address,data,mask)
    if suppress or not running then return end
    local pc=cpu.state["PC"].value
    if tick_pc(pc) then return end
    if (mask & 0xff00)~=0 then add("foreign",string.format("%06x:%x",address,pc)) end
    if (mask & 0x00ff)~=0 then add("foreign",string.format("%06x:%x",address+1,pc)) end
end
local function open_foreign_tap()
    if not foreign_tap then foreign_tap=program:install_write_tap(0x100000,0x10ffff,"vblank_foreign_ram",foreign_write) end
end
local function close_foreign_tap()
    if foreign_tap then foreign_tap:remove() foreign_tap=nil end
end
_G.mslug_vblank_tick_close_foreign=close_foreign_tap
taps[#taps+1]=program:install_read_tap(0x10008a,0x10008b,"vblank_tick_entry",function(address,data,mask)
    if suppress or samples>=limit then return end
    local pc=cpu.state["PC"].value
    if pc<0x1450 or pc>0x1456 or (mask & 0xff00)==0 then return end
    if running then
        print("REFERENCE_VBLANK_ABORT nested")
        running=false
        close_foreign_tap()
    end
    ticks=ticks+1
    suppress=true
    local forced=try_inject()
    suppress=false
    if forced then
    elseif queued_only then
        suppress=true
        local queued=program:read_u32(0x101092)~=0x101092
        suppress=false
        if not queued then return end
    elseif ticks%every~=0 then return end
    suppress=true
    sample={lspc={},palette={},other={},foreign={},sound_read={},sound_write={},watchdog=0,irqs=0,
        head=string.format("%02x %d %08x",cpu.state["D5"].value & 0xff,bank,cpu.state["SP"].value),
        before=full_work_ram()}
    suppress=false
    running=true
    open_foreign_tap()
end)
taps[#taps+1]=program:install_write_tap(0x10008c,0x10008d,"vblank_tick_exit",function(address,data,mask)
    if suppress or not running then return end
    local pc=cpu.state["PC"].value
    if pc<0x14de or pc>0x14e4 or (mask & 0xff00)==0 then return end
    running=false
    close_foreign_tap()
    suppress=true
    local after=full_work_ram()
    suppress=false
    samples=samples+1
    local function list(t) return #t>0 and table.concat(t,";") or "-" end
    print(string.format("REFERENCE_VBLANK_TICK %d %s %d %d %s %s %s %s %s %s %s %s",ticks,sample.head,sample.watchdog,
        sample.irqs,list(sample.sound_read),list(sample.sound_write),list(sample.palette),list(sample.other),
        list(sample.lspc),list(sample.foreign),sample.before,after))
end)
