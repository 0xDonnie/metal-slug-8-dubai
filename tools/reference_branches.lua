-- Silent MAME runner for tools/check_branches.py: runs one original routine per case on a given work RAM image, and records
-- which instructions followed one another.
--
-- MSLUG_CASES, one case per line:  ID PC A6 A0 IMAGE [OFFSET=BYTE]... [rN=LONG]...
--                                  (all but ID and IMAGE hexadecimal; A0 is - for a state; r0..r7 are D0..D7, otherwise 0)
-- MSLUG_OUT, one line per case:    ID STATUS A6 CYCLES changed OFFSET=BYTE ... vram ADDRESS=WORD ... edges FROM>TO ...
--   STATUS: 0 returned to the scheduler or by RTS, otherwise the exception's vector number, or 255 without an end. 47 is TRAP #15,
--   with which the game itself stops at a value that it takes for impossible.
--   CYCLES: of the 68000, from the routine's first instruction to its RTS, that included; interrupts are off.
--   changed: work RAM against the image as it was at the start, without the runner's own stack page 0x10F100..0x10F2FF.
--   edges: only those that no earlier case of this process had.

local cpu = manager.machine.devices[":maincpu"]
local prog = cpu.spaces["program"]
local state = cpu.state
local curpc, regs = state["CURPC"], {}
local TRAMPOLINE, FLAG, STACK = 0x10F280, 0x10F2FC, 0x10F200
local STOP = 0x002472                       -- the scheduler loop, behind its JSR (A0)

local cases = {}
for line in io.lines(os.getenv("MSLUG_CASES")) do cases[#cases + 1] = line end
local out = assert(io.open(os.getenv("MSLUG_OUT"), "wb"))

local booted, frames, index, waited = false, 0, 0, 0
local active, quiet, before, status = false, false, {}, 0
local seen, fresh, last, writes = {}, {}, 0, {}
local colours, bank = nil, 0
local credits = 0x0305                      -- the MVS credit bytes 0xD00034 and 0xD00035 that the native side gets too

-- Between the first instruction's fetch and the write to FLAG: measured before the first case on 0x09745E, two CLR.B and an RTS.
local began, idle = nil, nil
local CALIBRATION, KNOWN = 0x09745E, 48
local function ticks()
    local t = manager.machine.time
    return t.seconds * 12000000 + math.floor(t.attoseconds / 1e18 * 12000000 + .5)
end

local function finish()
    active = false
    quiet = true
    local cycles = ticks() - (began or ticks())
    if not idle then
        idle = cycles - KNOWN
        quiet = false
        return
    end
    local text = { string.format("%d %d %x %d changed", index, status, state["A6"].value & 0xFFFFFF, cycles - idle) }
    for at = 0, 0xFFFC, 4 do
        local now = prog:read_u32(0x100000 + at)
        if now ~= before[at] and not (at >= 0xF100 and at < 0xF300) then
            for k = 0, 3 do
                local new, old = (now >> (24 - 8 * k)) & 0xFF, (before[at] >> (24 - 8 * k)) & 0xFF
                if new ~= old then text[#text + 1] = string.format("%x=%x", at + k, new) end
            end
        end
    end
    quiet = false
    text[#text + 1] = "vram"
    for _, write in ipairs(writes) do text[#text + 1] = write end
    if colours then
        for at = 0, 0x3FFE, 2 do
            if colours[at] then text[#text + 1] = string.format("c%x=%x", 0x400000 + at, colours[at]) end
        end
        text[#text + 1] = string.format("c3a000f=%x", bank)
    end
    text[#text + 1] = "edges"
    for _, edge in ipairs(fresh) do
        text[#text + 1] = string.format("%x>%x", edge >> 24, edge & 0xFFFFFF)
        if status ~= 0 and status ~= 47 then seen[edge] = nil end       -- it says nothing about them: a later case may
    end
    out:write(table.concat(text, " "), "\n")
    out:flush()                                 -- the next state may crash MAME
end

local function trace(address)
    if not active then return end
    if not began then began = ticks() end
    local pc = curpc.value
    if pc ~= last then
        local edge = last << 24 | pc
        if not seen[edge] then
            seen[edge] = true
            fresh[#fresh + 1] = edge
        end
        last = pc
    end
end

taps = {
    prog:install_read_tap(0x000400, 0x0FFFFF, "p1", trace),
    prog:install_read_tap(0x200000, 0x2FFFEF, "p2", trace),
    prog:install_read_tap(TRAMPOLINE, TRAMPOLINE + 1, "last", trace),       -- the RTS that ends the routine
    prog:install_read_tap(STOP, STOP + 1, "stop", function(address)
        if not active or address ~= STOP then return end
        quiet = true
        prog:write_u32(STACK, TRAMPOLINE)
        quiet = false
        state["SP"].value = STACK
        return 0x4E75
    end),
    prog:install_read_tap(0x000008, 0x00002F, "exception", function(address)
        if active and status == 0 and not quiet then status = address >> 2 end
    end),
    prog:install_read_tap(0x0000BC, 0x0000BF, "trap", function()
        if active and status == 0 and not quiet then status = 47 end
    end),
    prog:install_write_tap(FLAG, FLAG + 1, "end", function(address, data)
        if active and data == 0x1234 then finish() end
    end),
    prog:install_read_tap(0xD00046, 0xD00047, "d00046", function() if active then return 0 end end),
    prog:install_read_tap(0xD00034, 0xD00035, "d00034", function() if active then return credits end end),
}
local vram_at, vram_step = 0, 1
-- What the VBlank interrupt's colour upload leaves in both banks of the video chip's colours, and which bank it shows.
taps[#taps + 1] = prog:install_write_tap(0x400000, 0x401FFF, "colours", function(address, data)
    if active and colours then colours[bank * 0x2000 + (address & 0x1FFE)] = data & 0xFFFF end
end)
taps[#taps + 1] = prog:install_write_tap(0x3A000E, 0x3A001F, "bank", function(address)
    if address & 0x1E == 0x0E then bank = 0 elseif address & 0x1E == 0x1E then bank = 1 end
end)
taps[#taps + 1] = prog:install_write_tap(0x3C0000, 0x3C0005, "lspc", function(address, data)
    if not active then return end
    if address == 0x3C0000 then vram_at = data & 0xFFFF
    elseif address == 0x3C0002 then
        writes[#writes + 1] = string.format("%x=%x", vram_at, data & 0xFFFF)
        vram_at = (vram_at + vram_step) & 0xFFFF
    else vram_step = data & 0xFFFF end
end)

local function start(line)
    local fields = {}
    for field in line:gmatch("%S+") do fields[#fields + 1] = field end
    index = tonumber(fields[1])
    local file = assert(io.open(fields[5], "rb"))
    local image = file:read(65536)
    file:close()
    quiet = true
    prog:write_u16(0x2FFFF0, 1)
    prog:write_u8(0x3A0013, 0)                  -- the cartridge's vectors, as in play: a case that crashed leaves the system ROM's
    for at = 0, 0xFFFC, 4 do
        local value = (at >= 0xF100 and at < 0xF300) and 0 or string.unpack(">I4", image, at + 1)
        before[at] = value
        prog:write_u32(0x100000 + at, value)
    end
    local d = {}
    for i = 6, #fields do
        local at, value = fields[i]:match("(%w+)=(%x+)")
        if at:sub(1, 1) == "r" then
            d[tonumber(at:sub(2))] = tonumber(value, 16)
        else
            at = tonumber(at, 16)
            prog:write_u8(0x100000 + at, tonumber(value, 16))
            before[at & 0xFFFC] = prog:read_u32(0x100000 + (at & 0xFFFC))
        end
    end
    if fields[4] == "-" then                    -- a state runs because the actor names it
        local actor = tonumber(fields[3], 16)
        prog:write_u32(actor, tonumber(fields[2], 16))
        for at = actor & 0xFFFC, (actor + 3) & 0xFFFC, 4 do before[at] = prog:read_u32(0x100000 + at) end
    end
    -- move.w #$1234, FLAG.l ; bra.s *
    prog:write_u16(TRAMPOLINE, 0x33FC)
    prog:write_u16(TRAMPOLINE + 2, 0x1234)
    prog:write_u32(TRAMPOLINE + 4, FLAG)
    prog:write_u16(TRAMPOLINE + 8, 0x60FE)
    prog:write_u32(STACK, TRAMPOLINE)
    prog:write_u8(0x300001, 0)
    quiet = false
    for i = 0, 7 do state["D" .. i].value = d[i] or 0 end
    for i = 0, 6 do state["A" .. i].value = 0 end
    state["A5"].value = 0x108000
    state["A0"].value = fields[4] == "-" and tonumber(fields[2], 16) or tonumber(fields[4], 16)     -- the scheduler jumps through A0
    state["A2"].value = 0x109204                -- left by the scene renderer (0x00297C) before the frame's first actor
    state["A6"].value = tonumber(fields[3], 16)
    state["SR"].value = 0x2700
    state["SP"].value = STACK
    state["PC"].value = tonumber(fields[2], 16)
    vram_at, vram_step = 0, 1
    colours, bank = tonumber(fields[2], 16) == 0x0845AE and {} or nil, 0
    fresh, writes, status, waited, last, began = {}, {}, 0, 0, tonumber(fields[2], 16), nil
    active = true
end

local next_case = 1
emu.register_frame_done(function()
    frames = frames + 1
    if not booted then
        booted = frames >= 260 and state["PC"].value < 0x100000
        if not booted then return end
    end
    prog:write_u8(0x300001, 0)
    if active then
        waited = waited + 1
        if status == 0 and waited <= 8 then return end
        if status == 0 then status = 255 end
        finish()
        return
    end
    if next_case > #cases then
        out:close()
        manager.machine:exit()
        return
    end
    if not idle then
        start(cases[1]:gsub("^%S+ %S+ %S+ %S+", string.format("0 %x 102000 0", CALIBRATION)):match("^%S+ %S+ %S+ %S+ %S+"))
        return
    end
    start(cases[next_case])
    next_case = next_case + 1
end)
