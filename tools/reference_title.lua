-- Run only via capture_title_reference.py. Observe the one-credit title until timeout.
local machine = manager.machine
local mem = machine.devices[":maincpu"].spaces["program"]
local coin = machine.ioport.ports[":AUDIO_COIN"]:field(1)
local start = machine.ioport.ports[":edge:joy:START"]:field(1)
local manual = os.getenv("MSLUG_TITLE_START") == "1"
local dir = assert(os.getenv("MSLUG_TITLE_DIR")) .. "/"
local tutorial = os.getenv("MSLUG_TUTORIAL") == "1"
local actors = tutorial and assert(io.open(dir .. "actors.txt", "w"))
local trace = assert(io.open(dir .. "title.csv", "w"))
trace:write("frame,request,mode,handler,timer,divider,credits,display,enable,blink,mask,check\n")
local frame, captured = 0, {}
title_subscription = emu.add_machine_frame_notifier(function()
    frame = frame + 1
    if frame == 1200 then coin:set_value(1) end
    if frame == 1206 then coin:set_value(0) end
    if manual and frame == 2580 then start:set_value(1) end
    if manual and frame == 2586 then start:set_value(0) end
    if frame < 1198 then return end
    local timer, blink = mem:read_u8(0x10fdda), mem:read_u8(0x1011ba)
    local handler = mem:read_u32(0x10114c)
    trace:write(string.format("%d,%02x,%02x,%06x,%02x,%02x,%02x,%02x,%02x,%02x,%02x,%08x\n",
        frame, mem:read_u8(0x10fdae), mem:read_u8(0x100088), handler, timer, mem:read_u8(0x10fddb),
        mem:read_u8(0xd00034), mem:read_u8(0x10fd91), mem:read_u8(0x10c313), blink, mem:read_u8(0x1011bb),
        mem:read_u32(0x10fdb0)))
    local phase = blink & 31
    local name
    if timer == 8 and handler == 0x08e972 and (phase == 6 or phase == 28) and not captured[phase] then
        name = phase == 6 and "title.rgb" or "blank.rgb"
        captured[phase] = true
    end
    if tutorial and frame >= 2580 then
        local a = 0x1010a4
        actors:write(string.format("%d %02x %02x %04x", frame, mem:read_u8(0x100000), mem:read_u8(0x10fd8e),
            mem:read_u16(0x10e7f6)))
        for i = 1,128 do
            a = mem:read_u32(a+8)
            if a == 0x1010a4 or a < 0x100000 or a > 0x10ff00 then break end
            local pc = mem:read_u32(a)
            if pc ~= 0x214a then
                actors:write(string.format(" %04x:%06x:%04x:%04x:%04x", a & 65535,pc,
                    mem:read_u16(a+0x28),mem:read_u16(a+0x2c),mem:read_u16(a+0x70)))
            end
        end
        actors:write("\n")
        if (frame >= 2588 and frame <= 2670 and frame % 2 == 0) or frame % 120 == 0 then
            local words = {}
            for addr = 0x100000,0x10fffe,2 do
                words[#words+1] = string.pack(">I2",mem:read_u16(addr))
            end
            local ram = assert(io.open(dir .. "scene_" .. frame .. ".ram","wb"))
            ram:write(table.concat(words))
            ram:close()
        end
        if frame % 60 == 0 then name = "scene_" .. frame .. ".rgb" end
    end
    if name then
        local raw,w,h = machine.screens[":screen"]:pixels()
        assert(w == 320 and h == 224)
        local rgb = {}
        for i=1,#raw,4 do
            local b,g,r = raw:byte(i,i+2)
            rgb[#rgb+1] = string.char(r,g,b)
        end
        local file = assert(io.open(dir .. name, "wb"))
        file:write(table.concat(rgb))
        file:close()
    end
    if frame == (tutorial and 5500 or 3250) then
        if actors then actors:close() end
        trace:close()
        print("TITLE_CAPTURE_DONE")
        machine:exit()
    end
end)
