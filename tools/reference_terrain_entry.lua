-- Disposable reference: sample calls of the terrain-collision entry P1 0x099D6A during the silent attract
-- sequence or a Mission 1 replay. A sample opens at the entry's first write (0x09745E clears 0x10C35F) when
-- the return address on the stack is 0x099D70, and closes when the final rts at 0x099E98 reads its return
-- address. Full work RAM is recorded at both points. Interrupt-owned writes are those made while the status
-- register's interrupt mask is raised (the game runs at mask 0; the vblank and timer handlers, including the BIOS
-- vblank handler and nested timer interrupts, run at mask 1..2).
if _G.mslug_terrain_entry_loaded then return end
_G.mslug_terrain_entry_loaded=true
local cpu=manager.machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local every=tonumber(os.getenv("MSLUG_TERRAIN_ENTRY_EVERY") or "13")
local limit=tonumber(os.getenv("MSLUG_TERRAIN_ENTRY_LIMIT") or "40")
local suppress=false
local open=nil
local function in_interrupt() return ((cpu.state["SR"].value >> 8) & 7) ~= 0 end
local seen,index=0,0
local function full_work_ram()
    local bytes={}
    for i=0,65535 do bytes[#bytes+1]=string.format("%02x",program:read_u8(0x100000+i)) end
    return table.concat(bytes)
end
local function list(t) return #t>0 and table.concat(t,";") or "-" end
_G.mslug_terrain_entry_taps={}
local taps=_G.mslug_terrain_entry_taps
taps[#taps+1]=program:install_write_tap(0x10c35e,0x10c35f,"terrain_entry_open",function(a,d,m)
    if suppress or open or in_interrupt() then return end
    local pc=cpu.state["PC"].value
    if pc<0x09745e or pc>0x097464 then return end
    suppress=true
    local sp=cpu.state["SP"].value
    if program:read_u32(sp)~=0x099d70 then suppress=false return end
    seen=seen+1
    if seen%every==0 and index<limit then
        open={sp=sp+8,a6=cpu.state["A6"].value,caller=program:read_u32(sp+4),foreign={},before=full_work_ram()}
    end
    suppress=false
end)
taps[#taps+1]=program:install_read_tap(0x100000,0x10ffff,"terrain_entry_ram",function(a,d,m)
    if suppress or not open then return end
    local q=cpu.state["PC"].value
    if in_interrupt() then return end
    if q<0x099e98 or q>0x099e9a or a~=open.sp-4 then return end
    suppress=true
    local after=full_work_ram()
    suppress=false
    index=index+1
    print(string.format("REFERENCE_TERRAIN_ENTRY %d %08x %08x %06x %s %s %s",index,open.sp,open.a6,open.caller,
        list(open.foreign),open.before,after))
    open=nil
end)
taps[#taps+1]=program:install_write_tap(0x100000,0x10ffff,"terrain_entry_foreign",function(a,d,m)
    if suppress or not open or not in_interrupt() then return end
    local q=cpu.state["PC"].value
    if (m & 0xff00)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a,q) end
    if (m & 0x00ff)~=0 then open.foreign[#open.foreign+1]=string.format("%06x:%x",a+1,q) end
end)
-- Liveness mode (MSLUG_TERRAIN_ENTRY_LIVENESS=1): after every return of 0x099D6A, the shared terrain scratch
-- 0x10C356..0x10C3B7 and 0x10C516..0x10C517 is marked stale; any later read of a stale byte before a write
-- prints REFERENCE_TERRAIN_SCRATCH_READ <address> <pc> once per (address, pc) pair.
if os.getenv("MSLUG_TERRAIN_ENTRY_LIVENESS")=="1" then
    local stale={}
    local reported={}
    local call_sp=nil
    local function in_scratch(a) return (a>=0x10c356 and a<=0x10c3b7) or a==0x10c516 or a==0x10c517 end
    taps[#taps+1]=program:install_write_tap(0x10c35e,0x10c35f,"terrain_live_open",function(a,d,m)
        if suppress or call_sp then return end
        local pc=cpu.state["PC"].value
        if pc<0x09745e or pc>0x097464 then return end
        suppress=true
        local sp=cpu.state["SP"].value
        if program:read_u32(sp)==0x099d70 then call_sp=sp+4 end
        suppress=false
    end)
    taps[#taps+1]=program:install_read_tap(0x100000,0x10ffff,"terrain_live_ret",function(a,d,m)
        if suppress or not call_sp or a~=call_sp then return end
        local q=cpu.state["PC"].value
        if q<0x099e98 or q>0x099e9a then return end
        call_sp=nil
        for b=0x10c356,0x10c3b7 do stale[b]=true end
        stale[0x10c516]=true stale[0x10c517]=true
    end)
    taps[#taps+1]=program:install_write_tap(0x10c356,0x10c517,"terrain_live_write",function(a,d,m)
        if suppress then return end
        if (m & 0xff00)~=0 then stale[a]=nil end
        if (m & 0x00ff)~=0 then stale[a+1]=nil end
    end)
    taps[#taps+1]=program:install_read_tap(0x10c356,0x10c517,"terrain_live_read",function(a,d,m)
        if suppress then return end
        local q=cpu.state["PC"].value
        for _,b in ipairs({(m & 0xff00)~=0 and a or nil,(m & 0x00ff)~=0 and a+1 or nil}) do
            if b and in_scratch(b) and stale[b] then
                local k=string.format("%06x %06x",b,q)
                if not reported[k] then reported[k]=true print("REFERENCE_TERRAIN_SCRATCH_READ "..k) end
            end
        end
    end)
end
