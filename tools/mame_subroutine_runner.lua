-- Reusable silent MAME 68000 subroutine runner for differential testing.
-- Configured via MSLUG_MAME_CASES_TXT and MSLUG_MAME_OUT_TXT.

local cpu = manager.machine.devices[":maincpu"]
local prog = cpu.spaces["program"]

local cases_path = assert(os.getenv("MSLUG_MAME_CASES_TXT"), "MSLUG_MAME_CASES_TXT missing")
local out_path = assert(os.getenv("MSLUG_MAME_OUT_TXT"), "MSLUG_MAME_OUT_TXT missing")

local function trim(s)
    return (s:gsub("^%s+", ""):gsub("%s+$", ""))
end

local function to_i16(u)
    u = u & 0xFFFF
    if u >= 0x8000 then return u - 0x10000 end
    return u
end

local function parse_cases(path)
    local list = {}
    local fh = assert(io.open(path, "r"))
    for line in fh:lines() do
        line = trim(line)
        if line ~= "" and line:sub(1, 1) ~= "#" then
            local c = { bank = 1, sr = 0x2700, a5 = 0x108000, lspc_mod = 1, stubs = {}, stops = {} }
            for token in line:gmatch("[^\t]+") do
                local k, v = token:match("^([^=]+)=(.*)$")
                if k then
                    if k == "id" or k == "ram_in" or k == "ram_out" or k == "vram_out" or k == "pal_out" then
                        c[k] = v
                    elseif k == "pc" or k == "bank" or k == "sr" or k == "d00046" or k == "d00034" or k == "lspc_mod" or
                           k:match("^[da][0-7]$") then
                        c[k] = tonumber(v, 16)
                    elseif k == "wband" and v ~= "" then
                        local addr_s, ymin_s, ymax_s, a0_s = v:match("^([^:]+):([^:]+):([^:]+):?(.*)$")
                        if addr_s then
                            c.wband = {
                                addr = tonumber(addr_s, 16),
                                ymin = to_i16(tonumber(ymin_s, 16)),
                                ymax = to_i16(tonumber(ymax_s, 16)),
                                a0 = (a0_s ~= nil and a0_s ~= "") and tonumber(a0_s, 16) or nil,
                            }
                        end
                    elseif k == "ports" and v ~= "" then
                        local p1_s, p2_s = v:match("^([^:]+):([^:]+)$")
                        if p1_s then
                            c.ports = {
                                p1 = tonumber(p1_s, 16) & 0xFF,
                                p2 = tonumber(p2_s, 16) & 0xFF,
                            }
                        end
                    elseif k == "stubs" and v ~= "" then
                        for item in v:gmatch("[^,]+") do
                            local a_s, car_s, d0_s = item:match("^([^:]+):([^:]*):?(.*)$")
                            if not a_s then a_s = item end
                            local stub = {
                                addr = tonumber(a_s, 16),
                                carry = (car_s == "0") and 0 or ((car_s == "1") and 1 or nil),
                                d0 = (d0_s ~= nil and d0_s ~= "" and d0_s ~= "k" and d0_s ~= "keep") and tonumber(d0_s, 16) or nil,
                            }
                            c.stubs[#c.stubs + 1] = stub
                        end
                    elseif k == "stops" and v ~= "" then
                        for a_s in v:gmatch("[^,]+") do
                            c.stops[#c.stops + 1] = tonumber(a_s, 16)
                        end
                    end
                end
            end
            list[#list + 1] = c
        end
    end
    fh:close()
    return list
end

local cases = parse_cases(cases_path)
local out_lines = {}

local frames = 0
local booted = false
local case_idx = 1
local case_active = false
local case_frames = 0
local case_taps = {}
local fault = nil
local stub_hits = {}
local stopped_at = 0
local suppress_taps = false
local hw_vram_log = {}
local hw_pal_bank0 = nil
local hw_pal_bank1 = nil
local hw_pal_active_bank = 0

local TRAMPOLINE_ADDR = 0x10F280
local TRAP_FLAG_ADDR = 0x10F2FC
local TRAP_SR_ADDR = 0x10F2FE
local STACK_TOP = 0x10F200

local function remove_case_taps()
    for _, t in ipairs(case_taps) do
        t:remove()
    end
    case_taps = {}
end

local function load_work_ram(path)
    local fh = assert(io.open(path, "rb"))
    local data = assert(fh:read(65536))
    fh:close()
    assert(#data == 65536, "Expected 65536-byte Work RAM input: " .. path)
    suppress_taps = true
    for i = 0, 0xF0FF do
        prog:write_u8(0x100000 + i, data:byte(i + 1))
    end
    for i = 0xF100, 0xF2FF do
        prog:write_u8(0x100000 + i, 0)
    end
    for i = 0xF300, 0xFFFF do
        prog:write_u8(0x100000 + i, data:byte(i + 1))
    end
    suppress_taps = false
end

local function dump_work_ram(path)
    suppress_taps = true
    local chunks = {}
    for i = 0, 65535 do
        chunks[#chunks + 1] = string.char(prog:read_u8(0x100000 + i))
    end
    suppress_taps = false
    local fh = assert(io.open(path, "wb"))
    fh:write(table.concat(chunks))
    fh:close()
end

local rts_tap = prog:install_write_tap(TRAP_FLAG_ADDR, TRAP_FLAG_ADDR + 1, "mame_sub_rts_trap", function(addr, data, mask)
    if suppress_taps or not case_active or data ~= 0x1234 then return end
    case_active = false
    local c = cases[case_idx]
    local d0 = cpu.state["D0"].value
    local d1 = cpu.state["D1"].value
    local d2 = cpu.state["D2"].value
    local d3 = cpu.state["D3"].value
    local d4 = cpu.state["D4"].value
    local d5 = cpu.state["D5"].value
    local d6 = cpu.state["D6"].value
    local d7 = cpu.state["D7"].value
    local a0 = cpu.state["A0"].value
    local a1 = cpu.state["A1"].value
    local a2 = cpu.state["A2"].value
    local a3 = cpu.state["A3"].value
    local a6 = cpu.state["A6"].value
    local sp = cpu.state["SP"].value
    local sr = prog:read_u16(TRAP_SR_ADDR)
    dump_work_ram(c.ram_out)
    if c.vram_out then
        local fh = assert(io.open(c.vram_out, "wb"))
        fh:write(table.concat(hw_vram_log))
        fh:close()
    end
    if c.pal_out then
        local chunks = {}
        for i = 0, 4095 do
            local w = hw_pal_bank0[i] or 0
            chunks[#chunks + 1] = string.char((w >> 8) & 0xFF, w & 0xFF)
        end
        for i = 0, 4095 do
            local w = hw_pal_bank1[i] or 0
            chunks[#chunks + 1] = string.char((w >> 8) & 0xFF, w & 0xFF)
        end
        chunks[#chunks + 1] = string.char(hw_pal_active_bank & 0xFF)
        local fh = assert(io.open(c.pal_out, "wb"))
        fh:write(table.concat(chunks))
        fh:close()
    end
    out_lines[#out_lines + 1] = string.format(
        "id=%s\tstatus=OK\td0=%08x\td1=%08x\td2=%08x\td3=%08x\td4=%08x\td5=%08x\td6=%08x\td7=%08x\ta0=%08x\ta1=%08x\ta2=%08x\ta3=%08x\ta6=%08x\tsp=%08x\tsr=%04x\tcarry=%d\tstopped_at=%08x\tstubs=%s\n",
        c.id, d0, d1, d2, d3, d4, d5, d6, d7, a0, a1, a2, a3, a6, sp, sr, sr & 1, stopped_at,
        #stub_hits > 0 and table.concat(stub_hits, ",") or "none")
    case_idx = case_idx + 1
end)

local function start_case(c)
    suppress_taps = true
    prog:write_u16(0x2FFFF0, c.bank or 1)
    load_work_ram(c.ram_in)
    -- Trampoline at 0x10F280: move.w SR, $10F2FE.l ; move.w #$1234, $10F2FC.l ; bra.s *
    prog:write_u16(TRAMPOLINE_ADDR + 0, 0x40F9)
    prog:write_u32(TRAMPOLINE_ADDR + 2, TRAP_SR_ADDR)
    prog:write_u16(TRAMPOLINE_ADDR + 6, 0x33FC)
    prog:write_u16(TRAMPOLINE_ADDR + 8, 0x1234)
    prog:write_u32(TRAMPOLINE_ADDR + 10, TRAP_FLAG_ADDR)
    prog:write_u16(TRAMPOLINE_ADDR + 14, 0x60FE)
    prog:write_u32(STACK_TOP, TRAMPOLINE_ADDR)
    prog:write_u8(0x300001, 0) -- kick Neo Geo watchdog between cases
    suppress_taps = false

    stub_hits = {}
    stopped_at = 0
    remove_case_taps()

    -- An exception (vectors 2 to 11) sends the program to the system ROM for good: name it instead of a bare timeout.
    fault = nil
    case_taps[#case_taps + 1] = prog:install_read_tap(0x000008, 0x00002F, "exception", function(addr, data, mask)
        if suppress_taps or not case_active or fault then return end
        suppress_taps = true
        local sp, words = cpu.state["SP"].value & 0xFFFFFF, {}
        for i = 0, 6 do words[#words + 1] = string.format("%04x", prog:read_u16(sp + i * 2)) end
        suppress_taps = false
        fault = string.format("%d frame %s", addr >> 2, table.concat(words, "."))
    end)

    for idx, st in ipairs(c.stubs) do
        local s = st
        case_taps[#case_taps + 1] = prog:install_read_tap(s.addr, s.addr + 1, "stub_" .. tostring(idx), function(addr, data, mask)
            if suppress_taps or not case_active or addr ~= s.addr then return end
            -- Avoid double-logging prefetch + decode read of the same stub word if PC is already inside s.addr
            local h = string.format("%x", s.addr)
            if #stub_hits == 0 or stub_hits[#stub_hits] ~= h or cpu.state["PC"].value ~= s.addr then
                stub_hits[#stub_hits + 1] = h
            end
            if s.d0 ~= nil then
                cpu.state["D0"].value = s.d0
            end
            if s.carry ~= nil then
                local sr = cpu.state["SR"].value
                if s.carry ~= 0 then
                    cpu.state["SR"].value = sr | 1
                else
                    cpu.state["SR"].value = sr & 0xFFFE
                end
            end
            return 0x4E75
        end)
    end

    for idx, stop_addr in ipairs(c.stops) do
        local target = stop_addr
        case_taps[#case_taps + 1] = prog:install_read_tap(target, target + 1, "stop_" .. tostring(idx), function(addr, data, mask)
            if suppress_taps or not case_active or addr ~= target then return end
            stopped_at = target
            suppress_taps = true
            prog:write_u32(STACK_TOP, TRAMPOLINE_ADDR)
            suppress_taps = false
            cpu.state["SP"].value = STACK_TOP
            return 0x4E75
        end)
    end

    if c.wband then
        local w = c.wband
        case_taps[#case_taps + 1] = prog:install_read_tap(w.addr, w.addr + 1, "wband", function(addr, data, mask)
            if suppress_taps or not case_active or addr ~= w.addr then return end
            local y = to_i16(cpu.state["D1"].value >> 16)
            local sr = cpu.state["SR"].value
            if y >= w.ymin and y < w.ymax then
                cpu.state["SR"].value = sr | 1
                if w.a0 ~= nil then
                    cpu.state["A0"].value = w.a0
                end
            else
                cpu.state["SR"].value = sr & 0xFFFE
            end
            return 0x4E75
        end)
    end

    if c.d00046 ~= nil then
        local b = c.d00046 & 0xFF
        case_taps[#case_taps + 1] = prog:install_read_tap(0xD00046, 0xD00047, "d00046", function(addr, data, mask)
            if suppress_taps or not case_active then return end
            return (b << 8) | b
        end)
    end

    if c.d00034 ~= nil then   -- the MVS credits of both players, four hex digits
        local w = c.d00034 & 0xFFFF
        case_taps[#case_taps + 1] = prog:install_read_tap(0xD00034, 0xD00035, "d00034", function(addr, data, mask)
            if suppress_taps or not case_active then return end
            return w
        end)
    end

    if c.ports then
        local p1 = c.ports.p1
        local p2 = c.ports.p2
        case_taps[#case_taps + 1] = prog:install_read_tap(0x300000, 0x300001, "port_p1", function(addr, data, mask)
            if suppress_taps or not case_active then return end
            return (p1 << 8) | p1
        end)
        case_taps[#case_taps + 1] = prog:install_read_tap(0x340000, 0x340001, "port_p2", function(addr, data, mask)
            if suppress_taps or not case_active then return end
            return (p2 << 8) | p2
        end)
    end

    hw_vram_log = {}
    if c.vram_out then
        local lspc_addr = 0
        local lspc_mod = c.lspc_mod or 1
        case_taps[#case_taps + 1] = prog:install_write_tap(0x3C0000, 0x3C0001, "lspc_addr", function(addr, data, mask)
            if suppress_taps or not case_active then return end
            lspc_addr = data & 0xFFFF
        end)
        case_taps[#case_taps + 1] = prog:install_write_tap(0x3C0002, 0x3C0003, "lspc_data", function(addr, data, mask)
            if suppress_taps or not case_active then return end
            local w = data & 0xFFFF
            hw_vram_log[#hw_vram_log + 1] = string.char(
                (lspc_addr >> 8) & 0xFF, lspc_addr & 0xFF,
                (w >> 8) & 0xFF, w & 0xFF)
            lspc_addr = (lspc_addr + lspc_mod) & 0xFFFF
        end)
        case_taps[#case_taps + 1] = prog:install_write_tap(0x3C0004, 0x3C0005, "lspc_mod", function(addr, data, mask)
            if suppress_taps or not case_active then return end
            lspc_mod = data & 0xFFFF
        end)
    end

    hw_pal_bank0 = nil
    hw_pal_bank1 = nil
    hw_pal_active_bank = 0
    if c.pal_out then
        hw_pal_bank0 = {}
        hw_pal_bank1 = {}
        for i = 0, 4095 do
            hw_pal_bank0[i] = 0
            hw_pal_bank1[i] = 0
        end
        case_taps[#case_taps + 1] = prog:install_write_tap(0x3A000E, 0x3A000F, "pal_bank0_sel", function(addr, data, mask)
            if suppress_taps or not case_active then return end
            hw_pal_active_bank = 0
        end)
        case_taps[#case_taps + 1] = prog:install_write_tap(0x3A001E, 0x3A001F, "pal_bank1_sel", function(addr, data, mask)
            if suppress_taps or not case_active then return end
            hw_pal_active_bank = 1
        end)
        case_taps[#case_taps + 1] = prog:install_write_tap(0x400000, 0x401FFF, "pal_ram_w", function(addr, data, mask)
            if suppress_taps or not case_active then return end
            local idx = ((addr - 0x400000) >> 1) & 0xFFF
            local tgt = (hw_pal_active_bank == 0) and hw_pal_bank0 or hw_pal_bank1
            local m = (mask ~= nil) and (mask & 0xFFFF) or 0xFFFF
            tgt[idx] = (tgt[idx] & (0xFFFF ~ m)) | (data & m)
        end)
    end

    for i = 0, 7 do
        cpu.state["D" .. i].value = c["d" .. i] or 0
    end
    for i = 0, 6 do
        cpu.state["A" .. i].value = c["a" .. i] or ((i == 5) and 0x108000 or 0)
    end
    cpu.state["SR"].value = c.sr or 0x2700
    cpu.state["SP"].value = STACK_TOP
    cpu.state["PC"].value = c.pc
    case_frames = 0
    case_active = true
end

local function on_frame()
    frames = frames + 1
    if not booted then
        if frames >= 260 and cpu.state["PC"].value < 0x100000 then
            booted = true
        else
            return
        end
    end
    prog:write_u8(0x300001, 0) -- keep Neo Geo watchdog fed across frames
    if case_active then
        case_frames = case_frames + 1
        if case_frames > 15 then
            local c = cases[case_idx]
            case_active = false
            remove_case_taps()
            out_lines[#out_lines + 1] = string.format("id=%s\tstatus=TIMEOUT\tpc=%08x\texception=%s\n", c.id, cpu.state["PC"].value, fault or "none")
            case_idx = case_idx + 1
        end
        return
    end
    if case_idx > #cases then
        rts_tap:remove()
        remove_case_taps()
        local fh = assert(io.open(out_path, "wb"))
        fh:write(table.concat(out_lines))
        fh:close()
        manager.machine:exit()
        return
    end
    start_case(cases[case_idx])
end

emu.register_frame_done(on_frame, "mame_subroutine_runner")
_G.mame_runner_rts_tap = rts_tap
