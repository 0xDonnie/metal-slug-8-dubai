-- Record long play in silent MAME for tools/check_full_play.py: work RAM and VRAM at every wait of the frame root.
--
-- Buttons are given per logic frame, not per display period, so that native play sees the same ones in the same frame even
-- where it takes a period more or less. A place in the recording is <entry>.<frame>: the entry counts how often the system
-- ROM has handed the machine to the cartridge up to its first root wait, the frame counts the waits since then.
--   MSLUG_PLAY_SCRIPT   file: "<entry>.<frame>:<pad>[:<start>[:<pad2>]]" or "<entry>.<frame>:<address>=<byte>", separated by
--                       commas, bits and bytes in hex; in force from that wait on
--   MSLUG_PLAY_OUT      recording, see `record`
--   MSLUG_PLAY_STOP     "<entry>.<frame>" of the last wait
--   MSLUG_PLAY_LOAD     a start state (include/mslug2/runtime/start_state.h) and MSLUG_PLAY_LOAD_AT, the frame notifier after
--                       which it replaces the machine's own at a root wait; entry 1 begins there. Until then
--                       MSLUG_PLAY_LEAD gives the buttons: "<frame notifier>:<pad>:<start>,..."
--   MSLUG_PLAY_EDGES    optional: "FROM>TO" for every two instructions that followed one another, for check_branches.py; slow
-- Only the controls' bits on the input ports and the script's work RAM bytes are changed.
collectgarbage("generational")
local out=assert(io.open(assert(os.getenv("MSLUG_PLAY_OUT")),"wb"))
local stop_entry,stop_frame=assert(os.getenv("MSLUG_PLAY_STOP")):match("^(%d+)%.(%d+)$")
stop_entry,stop_frame=tonumber(stop_entry),tonumber(stop_frame)
local machine=manager.machine
local cpu=machine.devices[":maincpu"]
local program=cpu.spaces["program"]
local items=machine.devices[":spritegen"].items
local function item(name) local id=assert(items["0/"..name],"missing MAME item "..name); return emu.item(id) end
local vram=item("m_videoram")
local sr,pc=cpu.state["SR"],cpu.state["PC"]

local script={}
do
    local file=assert(io.open(assert(os.getenv("MSLUG_PLAY_SCRIPT"))))
    for text in file:read("a"):gmatch("[^,%s]+") do
        local entry,frame,rest=text:match("^(%d+)%.(%d+):(.+)$")
        assert(entry,"bad script entry "..text)
        local key=tonumber(entry)<<32 | tonumber(frame)
        script[key]=script[key] or {}
        local address,value=rest:match("^(%x+)=(%x+)$")
        if address then table.insert(script[key],{address=tonumber(address,16),value=tonumber(value,16)})
        else
            local pad,start,pad2=rest:match("^(%x+):?(%x*):?(%x*)$")
            table.insert(script[key],{pad=tonumber(pad,16),start=tonumber(start,16),pad2=tonumber(pad2,16)})
        end
    end
    file:close()
end
local pad,start,pad2=0,0,0
local function guard(action)
    local ok,message=pcall(action)
    if not ok then print("FULL_PLAY_ERROR "..tostring(message)); machine:exit() end
end

local load_path,load_at=os.getenv("MSLUG_PLAY_LOAD") or "",tonumber(os.getenv("MSLUG_PLAY_LOAD_AT") or "0")
local waiting_for_state=load_path~=""
local suppress,period=false,0
local entry,frame,fresh,counted=0,0,true,0
local lspc_mode=0

local function private(offset)      -- check_system_return.py: STACK and SYSTEM_PRIVATE
    return offset>=0xf010 and offset<0xfd80 or offset>=0xfdbe and offset<0xfdda or offset>=0xfee0 and offset<0xfee8
        or offset>=0xfe80 and offset<0xfe90 or offset>=0xff00 or offset==0xfedc or offset==0xfedd or offset==0xfd81
        or offset==0xfec4 or offset>=0xfec7 and offset<=0xfec9
end
local function load_state(path)
    local file=assert(io.open(path,"rb")); local data=file:read("a"); file:close()
    assert(#data==0x10004+36+(0x8800+0x2000)*2 and data:sub(0x10005,0x10008)=="MSDS","not a start state: "..path)
    for i=0,0xffff do if not private(i) then program:write_u8(0x100000+i,data:byte(i+1)) end end
    program:write_u8(0xd00034,data:byte(0x10002)); program:write_u8(0xd00035,data:byte(0x10003))
    local function word(index) return (string.unpack(">I2",data,0x10009+index*2)) end
    item("m_vram_offset"):write(0,word(1)); item("m_vram_modulo"):write(0,word(2))
    program:write_u16(0x3c0006,word(3)); program:write_u16(0x3c0008,word(4)); program:write_u16(0x3c000a,word(5))
    program:write_u8(word(7)==0 and 0x3a0001 or 0x3a0011,0)
    for i=0,0x87ff do vram:write(i,word(16+i)) end
    for which=0,1 do
        program:write_u8(which==0 and 0x3a000f or 0x3a001f,0)
        for i=0,0xfff do program:write_u16(0x400000+i*2,word(16+0x8800+which*0x1000+i)) end
    end
    program:write_u8(word(6)==0 and 0x3a000f or 0x3a001f,0)
end

-- A record: entry (2 bytes), frame (4), display period (4), blocks (2), the VBlanks that P1 0x00170E counted when it ran in
-- this frame (1; the boss tune's delay, the only place where the game's logic sees how busy the 68000 is), then every block of 64 bytes that changed since the last
-- record as its number (2) and its contents. Blocks 0-1023 are work RAM, the next 1072 VRAM up to 0x85FF. Little endian;
-- work RAM bytes in the 68000's order.
local BLOCK=64
local last={}
local function changed(data,first,parts)
    for i=0,#data//BLOCK-1 do
        local block=data:sub(i*BLOCK+1,(i+1)*BLOCK)
        if last[first+i]~=block then last[first+i]=block; parts[#parts+1]=string.pack("<I2",first+i)..block end
    end
end
local function vram_bytes() return vram:read_block(0,0x8600*2) end     -- in the host's byte order
local function ram_bytes() return program:read_range(0x100000,0x10ffff,8) end
local function record()
    local parts={}
    changed(ram_bytes(),0,parts)
    changed(vram_bytes(),1024,parts)
    out:write(string.pack("<I2I4I4I2B",entry,frame,period,#parts,counted),table.concat(parts))
    counted=0
end
local function apply()
    for _,event in ipairs(script[entry<<32 | frame] or {}) do
        if event.address then program:write_u8(event.address,event.value)
        else pad,start,pad2=event.pad,event.start or start,event.pad2 or pad2 end
    end
end

local edges_path,seen,previous=os.getenv("MSLUG_PLAY_EDGES"),{},0
local function save_edges()
    if not edges_path then return end
    local file=assert(io.open(edges_path,"w"))
    for edge in pairs(seen) do file:write(string.format("%x>%x\n",edge>>24,edge & 0xffffff)) end
    file:close()
end
local done=false
local function wait_begins()
    if done then return end
    if waiting_for_state then
        if period<load_at then return end
        load_state(load_path); waiting_for_state=false; fresh=true; entry=0
    end
    if fresh then fresh=false; entry=entry+1; frame=0 else frame=frame+1 end
    record(); apply()
    if entry>stop_entry or entry==stop_entry and frame>=stop_frame then
        done=true; out:close(); save_edges(); print("FULL_PLAY_DONE"); machine:exit()
    end
end

taps={}
-- The root clears 0x105AD2 right before it waits (P1 0x001642). Its loop at 0x001650 is not watched: that would take most of
-- MAME's time. The word is cleared here already, as if the wait had begun.
taps[1]=program:install_write_tap(0x105ad2,0x105ad3,"play_wait",function()
    if suppress or ((sr.value >> 8) & 7)~=0 then return end
    local p=pc.value
    if p<0x1642 or p>0x164a then return end
    suppress=true; program:write_u16(0x105ad2,0); guard(wait_begins); suppress=false
end)
taps[2]=program:install_read_tap(0x000122,0x000123,"play_user",function() if not suppress then fresh=true end end)
taps[7]=program:install_read_tap(0x10008a,0x10008b,"play_count",function(_,data,mask)
    if suppress or (mask & 0xff00)==0 or ((sr.value >> 8) & 7)~=0 then return end
    local p=pc.value
    if p>=0x1714 and p<=0x171a then counted=data>>8 end
end)
taps[3]=program:install_read_tap(0x300000,0x300001,"play_p1",function(_,data) return data & 0x00ff | (~pad & 0xff)<<8 end)
taps[4]=program:install_read_tap(0x340000,0x340001,"play_p2",function(_,data) return data & 0x00ff | (~pad2 & 0xff)<<8 end)
taps[5]=program:install_read_tap(0x380000,0x380001,"play_start",function(_,data) return data & 0xf0ff | (~start & 0x0f)<<8 end)
taps[6]=program:install_read_tap(0x320000,0x320001,"play_coin",function(_,data) return start & 0x10~=0 and data & 0xfffe or data | 1 end)
if edges_path then
    local current=cpu.state["CURPC"]
    local function trace()
        local at=current.value
        if at==previous or entry==0 or done then return end
        seen[previous<<24 | at]=true; previous=at
    end
    taps[8]=program:install_read_tap(0x000400,0x0fffff,"play_edges_p1",trace)
    taps[9]=program:install_read_tap(0x200000,0x2fffef,"play_edges_p2",trace)
end
local lead={}
for at,keys,system in (os.getenv("MSLUG_PLAY_LEAD") or ""):gmatch("(%d+):(%x+):(%x+)") do
    lead[tonumber(at)]={tonumber(keys,16),tonumber(system,16)}
end
periods=emu.add_machine_frame_notifier(function()
    period=period+1
    if waiting_for_state and lead[period] then pad,start=lead[period][1],lead[period][2] end
end)
stopped=emu.add_machine_stop_notifier(function() if not done then out:close(); print("FULL_PLAY_ENDED_EARLY "..entry.."."..frame) end end)
print("FULL_PLAY_READY")
