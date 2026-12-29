-- Record what the Z80 sound driver does. Run by capture_sound_reference.py only. Everything is observed passively,
-- except the pressed buttons and coins of the scenario, the extra commands of a sweep, which go through the sound port, and
-- the register writes of the chip test, which come after the driver has been stopped.
--
-- Output in MSLUG_SOUND_DIR:
--   events.bin  12-byte records: kind, a, b, c (one byte each) and the time in 8 MHz sound clocks (little-endian u64)
--     1  YM2610 register write: a = port pair (0 or 1), b = register, c = value
--     2  the driver's NMI read a command: a = command
--     3  reply byte to the 68000: a = value
--     4  the timer interrupt read the sample end flags: a = flags
--     5  the main loop starts a tick; ram.bin holds the state just before it (the n-th record is the n-th block)
--     6  the driver stored a new random word at 0xF81C: a = low byte, b = high byte
--     7  the 68000 wrote the sound port: a = command, b = 1 when the system ROM did
--     8  a video frame starts: a, b, c = its number
--     9  with MSLUG_SOUND_POKES: this script has written c to the work RAM address a | b << 8, right after a record of kind 5
--   ram.bin     2,048 bytes (0xF800-0xFFFF) for every record of kind 5
--   edges.txt   with MSLUG_SOUND_EDGES: "FROM>TO" for every two instructions of the driver that followed one another
local dir=assert(os.getenv("MSLUG_SOUND_DIR")):gsub("\\","/").."/"
local machine=manager.machine
local sound=machine.devices[":audiocpu"]
local memory,ports=sound.spaces["program"],sound.spaces["io"]
local cpu=machine.devices[":maincpu"]
local main=cpu.spaces["program"]
local stop_frame=tonumber(os.getenv("MSLUG_SOUND_FRAMES") or "3600")
local fields={coin1=machine.ioport.ports[":AUDIO_COIN"]:field(1),start1=machine.ioport.ports[":edge:joy:START"]:field(1),
    start2=machine.ioport.ports[":edge:joy:START"]:field(4)}
for name,bit in pairs({up=1,down=2,left=4,right=8,a=0x10,b=0x20,c=0x40}) do
    fields[name]=machine.ioport.ports[":edge:joy:JOY1"]:field(bit)
end
local buttons={}
for when,name,length in (os.getenv("MSLUG_SOUND_EVENTS") or ""):gmatch("(%d+):([%w]+):(%d+)") do
    buttons[#buttons+1]={at=tonumber(when),field=fields[name] or error("unknown button "..name),length=tonumber(length)}
end
local commands={}
for when,value in (os.getenv("MSLUG_SOUND_COMMANDS") or ""):gmatch("(%d+):(%x+)") do commands[tonumber(when)]=tonumber(value,16) end
-- With empty NVRAM the machine restarts once and MAME runs this script again: the recording starts afresh. Close the old
-- files first, or their last buffers would later be written over the new ones.
for _,file in ipairs(sound_files or {}) do if io.type(file)=="file" then file:close() end end
local registers={}
for when,pair,reg,value in (os.getenv("MSLUG_SOUND_REGISTERS") or ""):gmatch("(%d+):(%d):(%x+):(%x+)") do
    local at=tonumber(when)
    registers[at]=registers[at] or {}
    table.insert(registers[at],{tonumber(pair),tonumber(reg,16),tonumber(value,16)})
end
local events=assert(io.open(dir.."events.bin","wb"))
local ram=assert(io.open(dir.."ram.bin","wb"))
sound_files={events,ram}
local function log(kind,a,b,c)
    if io.type(events)~="file" then return end
    events:write(string.pack("<BBBBI8",kind,a or 0,b or 0,c or 0,machine.time:as_ticks(8000000)))
end
local latch={0,0}
local bank,own
local low=0
-- MSLUG_SOUND_POKES=<seed>: random values in the numbers that instruments, tracks and commands set, to take the driver where no
-- song in the ROM takes it. Owners, places in the ROM, instrument numbers and the tracks' stacks stay as they are, and so do the
-- flags that a track is active or has ended: without them it runs on past its data, into the Z80's stack or a bank that does not exist.
local poke_places
local track_flags={}
if os.getenv("MSLUG_SOUND_POKES") then
    math.randomseed(tonumber(os.getenv("MSLUG_SOUND_POKES")))
    poke_places={0xf804,0xf805,0xf806,0xf807,0xf808,0xfdec,0xfded,0xfdee,0xfdef,0xfdf0,0xfdf1,0xfdf4,0xfdf5}
    local function record_of(base,size,count,first,last)
        for i=0,count-1 do for at=first,last do poke_places[#poke_places+1]=base+i*size+at end end
    end
    for _,range in ipairs({{0x03,0x10},{0x11,0x4c}}) do record_of(0xf81e,0x4d,3,range[1],range[2]) end      -- square waves
    record_of(0xf909,0x68,4,0x03,0x67)                                                                      -- FM
    record_of(0xfaab,0x29,6,0x03,0x10); record_of(0xfaab,0x29,6,0x15,0x15); record_of(0xfaab,0x29,6,0x1a,0x28)     -- samples
    record_of(0xfba1,0x5a,1,0x03,0x10); record_of(0xfba1,0x5a,1,0x1f,0x59)                                  -- the stream
    for _,tracks in ipairs({{0xfc02,14},{0xfdf8,8}}) do                                                     -- of the song, of effects
        record_of(tracks[1],0x23,tracks[2],0x09,0x09)
        record_of(tracks[1],0x23,tracks[2],0x0c,0x13)
        record_of(tracks[1],0x23,tracks[2],0x17,0x1b)
        for i=0,tracks[2]-1 do track_flags[tracks[1]+i*0x23+0x09]=true end
    end
end
local frame=0
local function poke()
    if not poke_places or frame<900 or math.random(3)>1 then return end
    for _=1,math.random(3) do
        local at=poke_places[math.random(#poke_places)]
        local kind=math.random(4)
        local value=kind==1 and math.random(0,3) or kind==2 and 0x80 or kind==3 and (memory:read_u8(at) ~ (1<<math.random(0,7))) or math.random(0,255)
        if track_flags[at] then value=memory:read_u8(at) ~ ({0x01,0x10,0x20,0x40})[math.random(4)] end
        memory:write_u8(at,value)
        log(9,at & 0xff,at>>8,value)
    end
end
taps={
    ports:install_write_tap(0,0xffff,"sound_ports",function(offset,data)
        local port=offset & 0xff
        if port==4 or port==6 then latch[(port>>1)-1]=data
        elseif port==5 or port==7 then log(1,(port-5)>>1,latch[((port-1)>>1)-1],data)
        elseif port==0x0c then log(3,data) end
    end),
    ports:install_read_tap(0,0xffff,"sound_reads",function(offset,data)
        local port=offset & 0xff
        if port==0 then log(2,data) elseif port==6 then log(4,data) end
    end),
    memory:install_write_tap(0xf800,0xf800,"tick",function(offset,data)
        if io.type(ram)~="file" then return end
        ram:write(memory:read_range(0xf800,0xffff,8))
        log(5,data)
        poke()
    end),
    memory:install_write_tap(0xf81c,0xf81d,"random",function(offset,data)
        if offset==0xf81c then low=data else log(6,low,data) end
    end),
    main:install_write_tap(0x320000,0x320001,"command",function(offset,data,mask)
        if mask & 0xff00 == 0 then return end
        -- During a sweep the game's own commands would come between the two bytes of a sweep's command: replace them by
        -- the last command that only chooses what the next number means.
        if bank and not own then data=(bank<<8) | (data & 0xff) end
        log(7,(data>>8) & 0xff,cpu.state["PC"].value>=0xc00000 and 1 or 0)
        return data
    end),
}
local seen,previous={},0
if os.getenv("MSLUG_SOUND_EDGES") then
    local current=sound.state["CURPC"]
    taps[#taps+1]=memory:install_read_tap(0x0000,0x5fff,"edges",function()
        local at=current.value
        if at~=previous then seen[previous<<16 | at]=true; previous=at end
    end)
end
subscription=emu.add_machine_frame_notifier(function()
    if io.type(events)~="file" then return end     -- the recording before a restart, or a finished one
    frame=frame+1
    log(8,frame & 0xff,(frame>>8) & 0xff,(frame>>16) & 0xff)
    for _,button in ipairs(buttons) do
        if frame==button.at then button.field:set_value(1) elseif frame==button.at+button.length then button.field:clear_value() end
    end
    if commands[frame] then
        local actions={[1]=true,[2]=true,[3]=true,[4]=true,[5]=true,[6]=true,[0x0c]=true,[0x0f]=true}
        if commands[frame]<0x20 then bank=actions[commands[frame]] and 0x0e or commands[frame] end
        own=true
        main:write_u8(0x320000,commands[frame])
        own=false
    end
    for _,write in ipairs(registers[frame] or {}) do
        ports:write_u8(4+2*write[1],write[2])
        ports:write_u8(5+2*write[1],write[3])
    end
    if frame==stop_frame then
        events:close(); ram:close()
        if next(seen) then
            local file=assert(io.open(dir.."edges.txt","w"))
            for edge in pairs(seen) do file:write(string.format("%x>%x\n",edge>>16,edge & 0xffff)) end
            file:close()
        end
        for _,tap in ipairs(taps) do tap:remove() end
        print("SOUND_CAPTURE_DONE")
        machine:exit()
    end
end)
