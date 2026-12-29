#include "terrain.h"

#include <bit>
#include <utility>

namespace mslug2::recomp::detail {

namespace {

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The two tile grids of the scene, the frame of an actor that stands on neither, and the eight moving platforms.
constexpr u32 kGrid = 0x10C538U, kSecondGrid = 0x10D5BEU, kScene = 0x10E76AU, kPlatforms = 0x10C3B6U, kPlatformsEnd = 0x10C516U;
constexpr u32 kPlatformBytes = 0x2CU;
constexpr u32 kObjectList = 0x0981F2U;

// The scratch block. "Edge": a screen edge has stopped the motion.
constexpr u32 kPassable = 0x10C356U;        // bit per shape that a slope lets through
constexpr u32 kOneWay = 0x10C35AU;          // 0: cells with bit 4, thin platforms, are empty
constexpr u32 kSnap = 0x10C35BU;            // the ground pulls even without a fall
constexpr u32 kThrough = 0x10C35CU;         // thin platforms do not hold
constexpr u32 kNoEdgeX = 0x10C35DU, kNoEdgeY = 0x10C35EU, kEdges = 0x10C35FU;
constexpr u32 kGroups = 0x10C360U;          // table that renames the cells' groups
constexpr u32 kFalling = 0x10C364U;
constexpr u32 kFlags = 0x10C366U;           // the result in D6
constexpr u32 kMarker = 0x10C368U;
constexpr u32 kCell = 0x10C36AU, kShape = 0x10C36CU;
constexpr u32 kScreenX = 0x10C36EU, kScreenY = 0x10C370U, kScreenW = 0x10C372U, kScreenH = 0x10C374U;
constexpr u32 kEdgeRight = 0x10C376U, kEdgeLeft = 0x10C377U, kEdgeUp = 0x10C378U, kEdgeDown = 0x10C379U;
constexpr u32 kBalance = 0x10C37AU;         // whose turn it is, the step across or the one down
constexpr u32 kCursor = 0x10C37EU;
constexpr u32 kStartX = 0x10C382U, kStartY = 0x10C386U, kPass = 0x10C38AU;
constexpr u32 kLastObject = 0x10C39AU, kFirstPass = 0x10C39EU, kLastDx = 0x10C3A0U, kLastDy = 0x10C3A4U;
constexpr u32 kBest = 0x10C3A8U, kBestObject = 0x10C3ACU, kBestSurface = 0x10C3B0U, kBestShape = 0x10C3B4U;
constexpr u32 kNextPlatform = 0x10C516U;

constexpr u32 kNone = 0x80000000U;          // no surface in this cell
constexpr u32 kSub = 0x7FFFFU;              // a place within a cell of 8 pixels
constexpr u32 kCellSize = 0x80000U;

constexpr s32 s(u32 value) { return static_cast<s32>(value); }
constexpr u32 asr(u32 value, int by) { return static_cast<u32>(s(value) >> by); }
constexpr u16 low(u32 value) { return static_cast<u16>(value); }
constexpr u16 high(u32 value) { return static_cast<u16>(value >> 16U); }
constexpr u32 with_low(u32 value, u16 word) { return (value & 0xFFFF0000U) | word; }
constexpr u32 swapped(u32 value) { return std::rotl(value, 16); }
constexpr u32 signed_byte(u8 value) { return static_cast<u32>(static_cast<std::int8_t>(value)); }
constexpr u32 signed_word(u16 value) { return static_cast<u32>(static_cast<std::int16_t>(value)); }

}  // namespace

const u8* Terrain::read(u32 at, u32 length) {
    static constexpr u8 nothing[4]{};
    if ((length & at & 1U) == 0U || length == 1U) {
        if (at < 0x100000U && at + length <= p1_.size()) return &p1_[at];
        // The second bank of P2: the only one that is in place while actors run.
        if (at >= 0x200000U && at < 0x300000U && at - 0x100000ULL + length <= p2_.size()) return &p2_[at - 0x100000U];
    }
    ok = false;
    return nothing;
}

u8 Terrain::B(u32 at) { return (at >> 20U) == 1U ? ram_.bytes[at & 0xFFFFU] : *read(at, 1U); }

u16 Terrain::W(u32 at) {
    if ((at >> 20U) == 1U && (at & 1U) == 0U) {
        const u32 offset = at & 0xFFFFU;
        return static_cast<u16>(ram_.bytes[offset] << 8U | ram_.bytes[offset + 1U]);
    }
    const auto* const p = read(at, 2U);
    return static_cast<u16>(p[0] << 8U | p[1]);
}

void Terrain::sw(u32 at, u16 value) {
    if ((at & 1U) != 0U) ok = false;
    sb(at, static_cast<u8>(value >> 8U));
    sb(at + 1U, static_cast<u8>(value));
}

// --- Cells ---

// 0x098BC6: the cell of the moving platform A0. D7: group and shape, D6: 0 or a byte that is not.
void Terrain::platform_cell(u16 x, u16 y) {
    const u32 map = L(a0 + 0x26U);
    const u32 column = low((signed_word(x) >> 3U) - signed_byte(B(map)));
    u32 row = (signed_word(y) >> 3U) - signed_byte(B(map + 1U));
    const u32 width = B(map + 2U);
    d6 = width;
    d7 = 0U;
    if (column >= width) {
        t += 130U;
        return;
    }
    t += 112U;
    const u32 height = B(map + 3U);
    row = low(~(row - height));
    if (row >= height) {
        t += 54U;
        return;
    }
    t += 140U + 2U * static_cast<u32>(std::popcount(width));
    d6 = B(map + 4U);
    d7 = u32{B(map + 5U)} << 16U | B(map + 10U + signed_word(low(column + row * width)));
}

// 0x0974BC: what is at pixel X/Y of the object A0 -> D7: the cell's group, and its shape times 4
void Terrain::cell(u16 x, u16 y) {
    if (a0 == 0U) {
        t += 40U;
        d7 = 0U;
        return;
    }
    t += a0 == kGrid ? 46U : a0 == kSecondGrid ? 72U : 74U;
    if (a0 == kGrid || a0 == kSecondGrid) {
        const u8 value = B(a0 + 0x86U + ((x & 0x1F8U) << 3U | (~u32{y} & 0x1F8U) >> 3U));
        u32 group = value >> 5U;
        t += 176U;
        if (const u32 names = L(kGroups); names != 0U) {
            group = B(names + group);
            t += 16U;
        }
        d7 = group << 16U | (value & 0xFU);
        d6 = (value & 0x10U) != 0U ? 0xFFU : 0U;
        t += d6 & 2U;
    } else {
        t += 30U;
        platform_cell(x, y);
    }
    t += 22U;
    if (high(d7) == 1U) {
        t += 24U;
        if (B(kEdges) != 0U) {      // group 1 does not exist for those who stay on the screen
            d6 = 0U;
            d7 = 0x10000U;
            t += 22U;
        }
    }
    t += 18U;
    if ((d6 & 0xFFU) != 0U) {
        t += 44U;
        sw(kFlags, W(kFlags) | 8U);
        if (B(kOneWay) == 0U) {
            t += 22U;
            d7 &= 0xFFFF0000U;
            return;
        }
    }
    if (low(d7) >= 0x12U) ok = false;       // TRAP #15
    t += 42U;
    d7 = with_low(d7, static_cast<u16>(low(d7) * 4U));
}

// 0x09756E: a shape that the motion D2/D3 leaves on its open side is no obstacle.
void Terrain::pass_shape() {
    u32 cycles = 0U;
    bool open = false;
    switch (low(d7) >> 2U) {
    case 1: case 2: case 3: case 4: open = s(d2) <= s(d3 << 2U); cycles = 30U; break;
    case 5: open = s(d2) <= s(d3); cycles = 14U; break;
    case 6: case 7: case 8: case 9: open = s(d2) >= s(0U - (d3 << 2U)); cycles = 36U; break;
    case 10: open = s(d3) >= s(0U - d2); cycles = 24U; break;
    case 11: case 12: open = s(d3) >= 0; cycles = 12U; break;
    case 13: open = s(d3) <= 0; cycles = 12U; break;
    case 16: open = s(d2) <= 0; cycles = 12U; break;
    case 17: open = s(d2) >= 0; cycles = 12U; break;
    default: break;
    }
    t += 40U + cycles;
    if (!open) return;
    t += 26U;
    d7 = 0U;
    sw(kFlags, W(kFlags) | 0x100U);
}

// 0x097606: the way across from D0/D1 to the surface of the shape D7 -> D7
void Terrain::distance_x() {
    const u32 x = d0 & kSub, y = d1 & kSub, shape = low(d7) >> 2U;
    const auto none = [&](u32 cycles) { t += cycles; d7 = kNone; };
    t += 24U;
    switch (shape) {
    case 1: case 2: case 3: case 4: {
        const u32 along = y - (shape - 1U) * 0x20000U, extra = shape == 1U ? 0U : 16U;
        if (along >= 0x20000U) return none(72U + extra);
        t += 108U + extra;
        d7 = (along << 2U) + ~x;
        return;
    }
    case 5: t += 70U; d7 = y + ~x; return;
    case 6: case 7: case 8: case 9: {
        const u32 along = y - (9U - shape) * 0x20000U, extra = shape == 9U ? 0U : 16U;
        if (along >= 0x20000U) return none(74U + extra);
        t += 116U + extra;
        d7 = ((0x20000U - along) << 2U) + ~x;
        return;
    }
    case 10: t += 70U; d7 = (~d1 & kSub) - x; return;
    case 15: case 16: case 17:
        if (B(kThrough) != 0U) return none(52U);
        if (shape != 15U) {
            t += 64U;
            d7 = shape == 16U ? ~x : ~d0 & kSub;
        } else if (B(kFalling) != 0U) {
            t += 86U;
            d7 = ~d0 & kSub;
        } else {
            t += 98U;
            d7 = ~x;
        }
        return;
    default: return none(28U);
    }
}

// 0x09782A: the way up or down
void Terrain::distance_y() {
    const u32 x = d0 & kSub, y = d1 & kSub, shape = low(d7) >> 2U;
    t += 24U;
    switch (shape) {
    case 1: case 2: case 3: case 4:
        t += shape == 1U ? 76U : 92U;
        d7 = (x >> 2U) + (shape - 1U) * 0x20000U - y;
        return;
    case 5: t += 64U; d7 = x - y; return;
    case 6: case 7: case 8: case 9:
        t += 98U;
        d7 = 0x7FFFFU - (shape - 6U) * 0x20000U - (x >> 2U) - y;
        return;
    case 10: t += 86U; d7 = 0x7FFFFU - x - y; return;
    case 11: t += 42U; d7 = ~d1 & kSub; return;
    case 12: case 13: t += 42U; d7 = ~y; return;
    case 15:
        if (B(kThrough) != 0U) {
            t += 52U;
            d7 = kNone;
        } else if (B(kFalling) != 0U) {
            t += 86U;
            d7 = ~d1 & kSub;
        } else {
            t += 98U;
            d7 = ~y;
        }
        return;
    default: t += 28U; d7 = kNone; return;
    }
}

// 0x0979D8: the angle of the shape D7
void Terrain::orientation() {
    t += 30U;
    d7 = with_low(d7, W(0x0979DEU + signed_word(low(d7))));
}

// --- Motion along a surface ---

void Terrain::ceiling() {       // 0x097C4C
    t += 66U;
    sw(kFlags, W(kFlags) | 0x10U);
    sb(kEdgeUp, 0xFFU);
    d3 = 0U;
}

void Terrain::ground() {        // 0x097C3A
    t += 66U;
    sw(kFlags, W(kFlags) | 0x40U);
    sb(kEdgeDown, 0xFFU);
    d3 = 0U;
}

// 0x097A26: turns the motion D2/D3 along the shape D7. Behind an edge of the screen the other part follows the open one.
void Terrain::project() {
    if ((d2 | d3) == 0U) {
        t += 38U;
        return;
    }
    const u32 edges = L(kEdgeRight);
    u16 down = low(edges);
    u16 across = high(edges);
    if (down == 0xFFFFU || across == 0xFFFFU) {
        t += down == 0xFFFFU ? 94U : 116U;
        d2 = d3 = 0U;
        return;
    }
    t += 106U;
    if (W(kCell) == 4U) {
        t += 10U;
        across = 0xFFFFU;
    }
    t += 40U;       // the jump, its table and the RTS
    const u32 shape = low(d7) >> 2U;
    if (shape == 0U || shape == 14U) return;
    if (shape == 11U || shape == 12U) { t -= 16U; return ground(); }
    if (shape == 13U) { t -= 16U; return ceiling(); }
    if (shape >= 15U) {
        if (s(d2) > 0) {
            t += 42U;
            sb(kEdgeRight, 0xFFU);
        } else if (s(d2) < 0) {
            t += 42U;
            sb(kEdgeLeft, 0xFFU);
        } else {
            t += 24U;
        }
        t += 24U;
        sw(kFlags, W(kFlags) | 4U);
        d2 = 0U;
        return;
    }
    sw(kFlags, W(kFlags) | 0x40U);
    const bool edged = across != 0U || down != 0U;
    const auto unless_minus_one = [&](u32& value) {
        if (value != 0xFFFFFFFFU) return;
        t += 6U;
        value = 0U;
    };
    t += edged ? 36U : 34U;
    if (shape <= 4U) {              // rises by 1 in 4
        if (edged) {
            const bool left = ((d2 - (d3 << 2U)) & kNone) != 0U;
            across &= left ? 0xFF00U : 0x00FFU;
            t += left ? 50U : 48U;
            if (across != 0U) {
                t += 2U + 18U + 24U;
                if (across == 0xFFU) {
                    t += 10U;
                    d2 += 3U;
                }
                d2 &= 0xFFFFFFFCU;
                d3 = asr(d2, 2);
            }
            down &= left ? 0x00FFU : 0xFF00U;
            t += 22U;
            if (down != 0U) {
                t += 18U;
                d2 = d3 << 2U;
            }
            t += 14U;
            if (across != 0U || down != 0U) return;
            t += 2U;
        }
        t += 34U;
        if ((d3 << 2U) == d2) return;
        t += 2U + 160U;
        d2 = asr((d2 << 2U) + d3, 4);
        u32 part = asr(d2, 4);
        d2 -= part;
        d2 += part = asr(part, 4);
        d2 -= part = asr(part, 4);
        d2 += part = asr(part, 4);
        unless_minus_one(d2);
        t += 26U;
        d3 = d2;
        d2 <<= 2U;
    } else if (shape == 5U) {       // rises by 1 in 1
        if (edged) {
            const bool right = ((d3 - d2) & kNone) == 0U;
            across &= right ? 0xFF00U : 0x00FFU;
            t += right ? 34U : 32U;
            if (across != 0U) {
                t += 6U;
                d3 = d2;
            }
            down &= right ? 0x00FFU : 0xFF00U;
            t += 22U;
            if (down != 0U) {
                t += 6U;
                d2 = d3;
            }
            t += 14U;
            if (across != 0U || down != 0U) return;
            t += 2U;
        }
        t += 32U;
        d2 += d3;
        unless_minus_one(d2);
        t += 24U;
        d3 = d2 = asr(d2, 1);
    } else if (shape <= 9U) {       // falls by 1 in 4
        if (edged) {
            // LSL.W: only the low word of the way down counts four times
            const bool left = ((with_low(d3, static_cast<u16>(d3 << 2U)) + d2) & kNone) != 0U;
            const u16 mask = left ? 0xFF00U : 0x00FFU;
            across &= mask;
            t += 54U;
            if (across != 0U) {
                t += 2U + 18U + 38U;
                if (across == 0xFFU) {
                    t += 10U;
                    d2 += 3U;
                }
                d2 &= 0xFFFFFFFCU;
                d3 = asr(0U - d2, 2);
            }
            down &= mask;
            t += 18U;
            if (down != 0U) {
                t += 24U;
                d2 = (0U - d3) << 2U;
            }
            t += 14U;
            if (across != 0U || down != 0U) return;
            t += 2U;
        }
        t += 34U;
        if ((d3 << 2U) + d2 == 0U) return;
        t += 2U + 160U;
        d3 = asr(d3 - (d2 << 2U), 4);
        u32 part = asr(d3, 4);
        d3 -= part;
        d3 += part = asr(part, 4);
        d3 -= part = asr(part, 4);
        d3 += part = asr(part, 4);
        unless_minus_one(d3);
        t += 32U;
        d2 = (0U - d3) << 2U;
    } else {                        // falls by 1 in 1
        if (edged) {
            const u16 mask = ((d2 + d3) & kNone) != 0U ? 0xFF00U : 0x00FFU;
            across &= mask;
            t += 44U;
            if (across != 0U) {
                t += 12U;
                d3 = 0U - d2;
            }
            down &= mask;
            t += 18U;
            if (down != 0U) {
                t += 12U;
                d2 = 0U - d3;
            }
            t += 14U;
            if (across != 0U || down != 0U) return;
            t += 2U;
        }
        t += 32U;
        d3 -= d2;
        unless_minus_one(d3);
        t += 30U;
        d3 = asr(d3, 1);
        d2 = 0U - d3;
    }
}

// 0x097C82: the same for a step up or down
void Terrain::project_down() {
    t += 18U;
    if (low(d7) != 0x3CU) return project();
    t += 2U;
    if (s(d3) > 0) {
        t += 14U;
        ceiling();
    } else if (s(d3) < 0) {
        t += 22U;
        ground();
    } else {
        t += 36U;
    }
}

// --- One step ---

// 0x097D08, 0x097FB6 and their like: the cell that D0/D1 have come to. A marker (shape 14) is empty itself, but lets a step
// across go through the shapes in kPassable afterwards.
template <Terrain::Axis axis> void Terrain::enter_cell() {
    t += 26U;
    cell(high(d0), high(d1));
    t += 18U;
    if (low(d7) == 0x38U) {
        t += 36U;
        sb(kMarker, 1U);
        d7 &= 0xFFFF0000U;
    } else if constexpr (axis == Axis::y) {
        t += 16U;
        sb(kMarker, 0U);
    } else if (B(kMarker) == 1U) {
        t += 28U + 42U;
        sb(kMarker, 2U);
        if (const u32 passable = L(kPassable); passable != 0U) {
            t += 2U + 26U + 10U;
            d7 = with_low(d7, static_cast<u16>(low(d7) >> 2U));
            if ((passable >> (d7 & 31U) & 1U) != 0U) {
                t += 30U;
                d7 &= 0xFFFF0000U;
                sw(kFlags, W(kFlags) | 0x20U);
            }
            d7 = with_low(d7, static_cast<u16>(low(d7) << 2U));
        }
    } else {
        t += 26U;
    }
    t += 24U;
    sl(kCell, d7);
}

// 0x097C92 across, 0x097F40 up or down: at most one cell of the motion. D7.b is 0 when nothing was in the way.
template <Terrain::Axis axis> void Terrain::step() {
    constexpr bool across = axis == Axis::x;
    u32& place = across ? d0 : d1;
    u32& way = across ? d2 : d3;
    const auto distance = [&] { t += 18U; if constexpr (across) distance_x(); else distance_y(); };
    const auto turn = [&] { t += 18U; if constexpr (across) project(); else project_down(); };
    const auto passes = [&] { t += 18U; pass_shape(); };
    // Moves on, looks at the new cell if it is one, and says whether it is.
    const auto move = [&](u32 by) {
        const u32 within = (place & kSub) + by;
        place += by;
        t += 2U;
        if (high(within) < 8U) return false;
        t += 2U;
        enter_cell<axis>();
        return true;
    };
    t += 30U;
    sb(kFalling, s(way) < 0 ? 0xFFU : 0U);
    if (way == 0U) {
        t += 22U;
        d7 = 0U;
        return;
    }
    d7 = with_low(d7, W(kShape));
    t += 26U;
    if (low(d7) != 0U) {
        t += 2U;
        distance();
        t += 24U;
        if (d7 != kNone) {
            t += 2U + 22U;
            if (s(d7 ^ way) >= 0) {
                t += 2U + 14U + 10U;
                if (s(d7) < 0) {
                    t += 10U;
                    ++d7;
                }
                if (d7 == 0U) {             // on the surface
                    t += 2U + 12U;
                    d7 = with_low(d7, W(kShape));
                    passes();
                    sw(kShape, low(d7));
                    t += 22U;
                    if (low(d7) != 0U) {
                        t += 2U;
                        turn();
                    }
                    t += 20U;
                    d7 = 0xFFFFFFFFU;
                    return;
                }
                t += 30U;
                if (s((d7 - way) ^ d7) < 0) {     // reaches it
                    t += 2U + 72U;
                    const u16 shape = W(kShape);
                    move(d7);
                    way -= d7;              // the new cell, not the way, if it was one: so the original
                    t += 12U + 4U;
                    d7 = with_low(d7, shape);
                    passes();
                    t += 14U;
                    if (low(d7) != 0U) {
                        t += 2U;
                        turn();
                    }
                    t += 20U;
                    d7 = 0xFFFFFFFFU;
                    return;
                }
                t += 56U;
                move(way);
                t += 24U;
                way = 0U;
                d7 = 0U;
                return;
            }
        }
    }
    const u32 all = way;
    t += 28U;
    if (s(way) > s(kCellSize)) {
        t += 24U;
        way = kCellSize;
    } else {
        t += 24U;
        if (s(way) < -s(kCellSize)) {
            t += 14U;
            way = 0U - kCellSize;
        }
    }
    const u32 rest = all - way;
    const u16 before = W(kShape);
    d7 = 0U;
    t += 96U;
    move(way);
    way = rest;
    t += 38U;
    if (before == 0x3CU) {
        t += 2U + 18U;
        if (low(d7) == 0x3CU) {
            t += 22U;
            d7 = 0U;
            return;
        }
    }
    t += 14U;
    if (low(d7) == 0U) {
        t += 16U;
        return;
    }
    t += 2U;
    distance();
    t += 24U;
    if (d7 == kNone) {
        t += 16U;
        return;
    }
    t += 2U + 14U;
    if (s(d7) >= 0) {
        t += 10U;
        ++d7;
    }
    const u8 back = s(d7) < 0 ? 0xFFU : 0U;
    t += 30U + (back & 2U);
    sb(kFalling, B(kFalling) ^ back);
    if (B(kFalling) == 0U) {
        t += 16U;
        return;
    }
    t += 2U;
    way -= d7;
    const u32 out = d7;
    d7 = with_low(d7, W(kShape));
    t += 32U;
    passes();
    t += 14U;
    if (low(d7) == 0U) {
        t += 2U + 34U;
        way += out;
        d7 = 0xFFFFFFFFU;
        return;
    }
    turn();
    t += 68U;
    move(out);
    t += 20U;
    d7 = 0xFFFFFFFFU;
}

// 0x098156: the motion D2/D3 from D0/D1 through the object A0, cell by cell, along both axes in turn
void Terrain::sweep() {
    sb(kMarker, 0U);
    t += 54U;
    cell(high(d0), high(d1));
    sl(kCell, d7);
    t += 34U;
    if (low(d7) == 0x38U) {
        t += 18U;
        sb(kMarker, 1U);
    }
    t += 18U;
    if (low(d7) == 0x3CU) {
        t += 22U;
        sw(kFlags, W(kFlags) | 0x200U);
    }
    t += 32U;
    sl(kBalance, 0U);
    const auto clear = [&] { t += 26U; sl(kBalance, 0U); };
    const auto length = [&](u32 value) {
        t += 14U;
        if (s(value) >= 0) return value;
        t += 8U;
        return 0U - value;
    };
    while ((d2 | d3) != 0U && going()) {
        t += 24U + 26U + 18U + 14U + 14U;
        if (s(L(kBalance)) >= 0) {
            t += 2U;
            step<Axis::x>();
            if ((d7 & 0xFFU) != 0U) clear();
            if (d2 == 0U) clear();
            sl(kBalance, L(kBalance) - length(d3));
            t += 44U;
        } else {
            step<Axis::y>();
            if ((d7 & 0xFFU) != 0U) clear();
            if (d3 == 0U) clear();
            sl(kBalance, L(kBalance) + length(d2));
            t += 34U;
        }
    }
    t += 38U;
}

// --- The objects that have cells ---

void Terrain::first_object() {      // 0x0981FE
    t += 68U;
    sl(kCursor, kObjectList);
    sw(kNextPlatform, 0U);
}

void Terrain::next_object() {       // 0x09820C -> A1
    t += 16U;
    u32 cursor = L(kCursor);
    while (going()) {
        a1 = L(cursor);
        t += 32U;
        if (a1 == 0U) {
            t += 12U;
            next_platform();
            return;
        }
        cursor += 4U;
        sl(kCursor, cursor);
        const u32 map = L(a1 + 0x2CU);
        t += 2U + 58U;
        if (map == 0U) {
            t += 2U;
            continue;
        }
        t += 34U;
        if (L(map + 4U) == 0U) {
            t += 2U;
            continue;
        }
        t += 16U;
        return;
    }
}

// 0x098A7E: the next moving platform whose way, this frame, touches that of the actor (D0..D3 in A0's frame)
void Terrain::next_platform() {
    u32 slot = W(kNextPlatform);
    t += 34U;
    if (slot >= 8U) {
        t += 30U;
        a1 = 0U;
        return;
    }
    t += 138U + 2U * static_cast<u32>(std::popcount(slot));
    u32 x = d0, y = d1, to_x = d0 + d2, to_y = d1 + d3;
    if (a0 != 0U) {
        t += 74U;
        x += L(a0 + 0x1CU);
        y += L(a0 + 0x20U);
        to_x += L(a0 + 0x14U);
        to_y += L(a0 + 0x18U);
    }
    const auto order = [&](u32& from, u32& to) {
        if (s(to) >= s(from)) return;
        t += 8U;
        std::swap(from, to);
    };
    t += 40U;
    order(x, to_x);
    order(y, to_y);
    const u32 self = a6 + 0x28U;
    a1 = kPlatforms + slot * kPlatformBytes;
    const auto touches = [&] {
        t += 38U;
        if (B(a6 + 0x68U) == slot) return false;                    // its own
        t += 2U + 36U;
        const u32 map = L(a1 + 0x26U);
        if (map == 0U) return false;
        t += 2U + 36U;
        u32 parent = L(a1 + 0x10U);
        for (int depth = 0; parent != 0U; ++depth) {                // or one that it carries
            t += 2U + 16U;
            if (parent == self) return false;
            t += 2U;
            if (depth == 3) break;
            t += 36U;
            parent = L(parent + 0x10U);
        }
        const auto pixels = [](u32 cells) { return u32{low(cells << 3U)} << 16U; };
        const u32 left = pixels(signed_byte(B(map))), foot = pixels(signed_byte(B(map + 1U)));
        u32 px = left + L(a1 + 0x14U), py = foot + L(a1 + 0x18U), qx = left + L(a1 + 0x1CU), qy = foot + L(a1 + 0x20U);
        t += 160U + 16U + 16U;
        order(px, qx);
        order(py, qy);
        if (s(to_x) < s(px)) return false;
        t += 2U + 16U;
        if (s(to_y) < s(py)) return false;
        t += 2U + 84U;
        const u32 width = pixels(B(map + 2U)), height = pixels((B(map + 3U) + 1U) & 0xFFU);
        if (s(x) >= s(qx + width)) return false;
        t += 2U + 24U;
        if (s(y) >= s(qy + height)) return false;
        t += 2U + 10U;
        return true;
    };
    while (going()) {
        const bool found = touches();
        sw(kNextPlatform, static_cast<u16>(++slot));
        if (found) {
            t += 76U;
            return;
        }
        t += 52U;
        a1 += kPlatformBytes;
        if (a1 >= kPlatformsEnd) break;
    }
    t += 70U;
    a1 = 0U;
}

// 0x002F5A: D0/D1 are where the actor was (the frame's last place), D2/D3 become the way relative to the frame's own.
void Terrain::rebase() {
    t += 16U;
    if (a0 == a1) {
        t += 18U;
        return;
    }
    t += 36U + 20U + 32U;
    d2 += d0;
    d3 += d1;
    if (a0 != 0U) {
        t += 74U;
        d0 += L(a0 + 0x1CU);
        d1 += L(a0 + 0x20U);
        d2 += L(a0 + 0x14U);
        d3 += L(a0 + 0x18U);
    }
    if (a1 != 0U) {
        t += 74U;
        d0 -= L(a1 + 0x1CU);
        d1 -= L(a1 + 0x20U);
        d2 -= L(a1 + 0x14U);
        d3 -= L(a1 + 0x18U);
    }
    d2 -= d0;
    d3 -= d1;
}

// 0x09823C: the motion ends at the edges of the screen
void Terrain::bounds() {
    t += 22U;
    if (B(kEdges) == 0U) {
        t += 18U;
        return;
    }
    t += 22U;
    if (B(kNoEdgeX) != 0U) {
        t += 18U;
        return;
    }
    const auto edge = [&](u32 place, u32& way, u32 from, u32 length, u32 far, u32 near) {
        t += 14U;
        if (way == 0U) return;
        t += 2U + 10U;
        if (s(way) >= 0) {
            t += 2U + 64U + 10U;
            const u32 left = (u32{low(u32{W(from)} + W(length))} << 16U) - 1U - place;
            if (s(way) <= s(left)) return;
            t += 22U;
            way = left;
            sb(far, 0xFFU);
        } else {
            t += 44U;
            const u32 left = (u32{W(from)} << 16U) - place;
            if (s(way) >= s(left)) return;
            t += 22U;
            way = left;
            sb(near, 0xFFU);
        }
    };
    edge(d0, d2, kScreenX, kScreenW, kEdgeRight, kEdgeLeft);
    t += 22U;
    if (B(kNoEdgeY) == 0U) {
        t += 2U;
        edge(d1, d3, kScreenY, kScreenH, kEdgeUp, kEdgeDown);
    }
    t += 16U;
}

// 0x0982E2: moves from D0/D1 in A0's frame by D2/D3 through every object, twice if one of them changed the motion, and takes the
// highest floor under the end. Leaves the new place in A0's new frame, the way that was gone in D2/D3, the flags in D6 and the
// surface in D7.
void Terrain::drive() {
    const auto limit = [&](u32& way) {
        t += 24U;
        if (s(way) > 0xFFFFFF) {
            t += 24U;
            way = 0xFFFFFFU;
            return;
        }
        t += 24U;
        if (s(way) >= -0x1000000) return;
        t += 14U;
        way = 0xFF000000U;
    };
    t += 12U;
    limit(d2);
    limit(d3);
    t += 254U;
    sw(kFlags, 0U);
    sl(kEdgeRight, 0U);
    a1 = 0U;
    rebase();
    a0 = 0U;
    sl(kStartX, d0);
    sl(kStartY, d1);
    bounds();
    sl(kLastObject, 0U);
    sl(kLastDx, kNone);
    sl(kLastDy, kNone);
    sb(kFirstPass, 0xFFU);
    first_object();
    next_object();
    const auto stopped = [&] {
        t += 88U;
        if (W(kEdgeRight) == 0xFFFFU) { t -= 2U; return true; }
        t += 26U;
        if (W(kEdgeUp) == 0xFFFFU) return true;
        t += 2U;
        return false;
    };
    if (a1 != 0U) {
        t += 2U;
        while (going()) {
            t += 52U;
            rebase();
            a0 = a1;
            if (a0 == L(kLastObject)) break;
            t += 2U + 88U;
            sl(kPass, d0);
            sl(kPass + 4U, d1);
            sl(kPass + 8U, d2);
            sl(kPass + 12U, d3);
            sweep();
            if (W(kShape) == 0x3CU) {
                t += 22U;
                sw(kFlags, W(kFlags) | 0x200U);
            }
            d2 = d0 - L(kPass);
            d3 = d1 - L(kPass + 4U);
            d0 = L(kPass);
            d1 = L(kPass + 4U);
            t += 82U;
            const bool same_x = d2 == L(kPass + 8U);
            t += same_x ? 28U : 2U;
            if (same_x && d3 == L(kPass + 12U)) {
                t += 26U;
                if (L(kLastObject) == 0U) {
                    t += 18U;
                    sl(kLastObject, a0);
                }
            } else {
                if (same_x) t += 2U;
                sw(kFlags, W(kFlags) | 2U);
                sl(kLastObject, 0U);
                sb(kFirstPass, 0U);
                if (stopped()) {
                    t += 30U;
                    sw(kFlags, W(kFlags) | 0x80U);
                    break;
                }
                t += 10U;
            }
            t += 38U;
            next_object();
            if (a1 == 0U) {
                t += 2U + 22U;
                if (B(kFirstPass) == 0U) {
                    t += 2U;
                    rebase();
                    a0 = 0U;
                    bounds();
                    t -= 10U;               // the same two tests, behind less than above
                    bool ends = stopped();
                    if (!ends) {
                        t += 28U;
                        if (d2 == L(kLastDx)) {
                            t += 2U + 28U;
                            ends = d3 == L(kLastDy);
                            if (ends) t += 2U;
                        }
                    }
                    if (ends) {
                        t += 30U;
                        sw(kFlags, W(kFlags) | 0x80U);
                        break;
                    }
                    t += 28U;
                    sl(kLastDx, d2);
                    sl(kLastDy, d3);
                }
                t += 52U;
                sb(kFirstPass, 0xFFU);
                first_object();
                next_object();
            }
            t += 10U;
        }
    }

    // 0x09845C
    d0 += d2;
    d1 += d3;
    const u32 x = d0, y = d1, dy = d3, frame = a0;
    t += 158U;
    surface_at();
    d0 = x;
    d1 = y;
    a0 = frame;
    if (d6 == 0xFFFFFFFFU) {                // stands on it
        t += 2U + 42U + 14U;
        sw(kFlags, W(kFlags) | 1U);
        if (high(d7) == 4U) {
            t += 14U;
            a1 = kScene;
        }
    } else {
        t += 24U;
        bool holds = false;
        if (d6 != kNone) {
            t += 2U + 22U;
            holds = B(kSnap) != 0U;
            if (!holds) {
                t += 2U + 34U;
                if ((W(kFlags) & 4U) != 0U) {
                    t += 2U + 14U;
                    holds = s(dy) < 0;
                    if (!holds) t += 2U;
                }
            }
        }
        if (!holds) {
            t += 22U;
            a1 = kScene;
        } else {
            t += 20U + 24U + 62U;
            if (a0 != 0U) {
                t += 38U;
                d0 += L(a0 + 0x14U);
                d1 += L(a0 + 0x18U);
            }
            a0 = a1;
            if (a0 != 0U) {
                t += 38U;
                d0 -= L(a0 + 0x14U);
                d1 -= L(a0 + 0x18U);
            }
            d1 += ++d6;
            sw(kFlags, W(kFlags) | 1U);
            if (W(kBestSurface) == 4U) {
                t += 14U;
                a1 = kScene;
            }
        }
    }
    d2 = d0;
    d3 = d1;
    t += 28U + 56U + 76U;
    if (a0 != 0U) {
        t += 38U;
        d2 += L(a0 + 0x14U);
        d3 += L(a0 + 0x18U);
    }
    d0 = L(kStartX);
    d1 = L(kStartY);
    a0 = a1;
    if (a0 != 0U) {
        t += 74U;
        d0 -= L(a0 + 0x1CU);
        d1 -= L(a0 + 0x20U);
        d2 -= L(a0 + 0x14U);
        d3 -= L(a0 + 0x18U);
    }
    std::swap(d0, d2);
    std::swap(d1, d3);
    d2 = d0 - d2;
    d3 = d1 - d3;
    d7 = L(kBestSurface);
    d6 = with_low(d6, W(kFlags));
}

// --- Surfaces below a point ---

void Terrain::begin_surface() {
    t += 148U;
    sw(kBestShape, 0U);
    sl(kBestObject, 0U);
    sl(kBest, kNone);
    sl(kBestSurface, 0x4000U);
    sb(kFalling, 0xFFU);
    d2 = 0U;
    d3 = 0U - kCellSize;
    first_object();
    next_object();
}

void Terrain::to_object() {     // D0/D1 from A0's frame to A1's
    t += 20U;
    if (a0 != 0U) {
        t += 38U;
        d0 += L(a0 + 0x14U);
        d1 += L(a0 + 0x18U);
    }
    d0 -= L(a1 + 0x14U);
    d1 -= L(a1 + 0x18U);
    a0 = a1;
}

void Terrain::keep_surface() {
    sl(kBest, d7);
    d7 = L(kCell);
    sw(kBestShape, low(d7));
    orientation();
    sl(kBestSurface, d7);
    sl(kBestObject, a0);
    t += 110U;
}

// 0x098544: the highest surface in the cells at D0/D1 and below -> D6 its distance, D7 its kind, A1 its object
void Terrain::surface_at() {
    begin_surface();
    while (a1 != 0U && going()) {
        t += 22U;
        to_object();
        t += 70U;
        if ((W(kFlags) & 0x20U) != 0U) {
            t += 16U;
            d7 = 0U;
        } else {
            t += 26U;
            cell(high(d0), high(d1));
            t += 26U;
            pass_shape();
        }
        sl(kCell, d7);
        t += 34U;
        distance_y();
        t += 28U;
        bool seen = true;
        if (d7 <= kNone) {
            t += 2U + 42U;
            d1 -= kCellSize;
            cell(high(d0), high(d1));
            t += 34U;
            bool inside = false;            // the lower cell is as full as this one
            if (W(kShape) == 0x3CU) {
                t += 2U + 18U;
                inside = low(d7) == 0x3CU;
                if (inside) t += 2U + 26U;
            }
            if (!inside) {
                t += 18U;
                pass_shape();
                sl(kCell, d7);
                t += 34U;
                distance_y();
                t += 24U + 16U;
                if (d7 != kNone) {
                    t += 18U;
                    d7 -= kCellSize;
                }
            }
            d1 += kCellSize;
            seen = !inside;
        }
        if (seen) {
            t += 24U;
            if (d7 > kNone) {
                t += 2U + 28U;
                if (d7 > L(kBest)) {
                    t += 2U;
                    keep_surface();
                }
            }
        }
        t += 28U;
        next_object();
    }
    t += 96U;
    d6 = L(kBest);
    d5 = W(kBestShape);
    d7 = L(kBestSurface);
    a1 = L(kBestObject);
}

// 0x098664: much the same for an actor that walks. The last of several equally high surfaces counts here, not the first.
void Terrain::surface_below() {
    begin_surface();
    while (a1 != 0U && going()) {
        t += 22U;
        to_object();
        t += 66U;
        cell(high(d0), high(d1));
        t += 26U;
        pass_shape();
        sl(kCell, d7);
        t += 34U;
        distance_y();
        t += 24U;
        bool seen = true;
        if (d7 <= kNone) {
            t += 2U + 42U;
            d1 -= kCellSize;
            cell(high(d0), high(d1));
            t += 26U;
            pass_shape();
            t += 26U;
            bool inside = false;
            if (W(kShape) == 0x3CU) {
                t += 2U + 18U;
                inside = low(d7) == 0x3CU;
                if (inside) t += 2U + 26U;
            }
            if (!inside) {
                sl(kCell, d7);
                t += 34U;
                distance_y();
                t += 24U + 16U;
                if (d7 != kNone) {
                    t += 18U;
                    d7 -= kCellSize;
                }
            }
            d1 += kCellSize;
            seen = !inside;
        }
        if (seen) {
            t += 24U;
            if (d7 != kNone) {
                t += 2U + 28U;
                if (d7 >= L(kBest)) {
                    t += 2U;
                    keep_surface();
                }
            }
        }
        t += 28U;
        next_object();
    }
    t += 96U;
    d6 = L(kBest);
    d5 = W(kBestShape);
    d7 = L(kBestSurface);
    a1 = L(kBestObject);
}

bool Terrain::find_kind() {
    const u32 x = d0, y = d1, frame = a0;
    const u16 kind = low(d7);
    t += 80U;
    sw(kCell, kind);
    first_object();
    next_object();
    while (a1 != 0U && going()) {
        t += 22U;
        to_object();
        t += 66U;
        cell(high(d0), high(d1));
        t += 34U;
        d7 = swapped(d7);
        if (low(d7) == kind) {
            t += 48U;
            return true;
        }
        t += 30U;
        next_object();
    }
    t += 92U;
    d0 = x;
    d1 = y;
    a0 = frame;
    return false;
}

bool Terrain::occupied() {
    t += 36U;
    first_object();
    next_object();
    while (a1 != 0U && going()) {
        t += 22U;
        to_object();
        t += 66U;
        cell(high(d0), high(d1));
        t += 22U;
        if (low(d7) != 0U) {
            t += 36U;
            return true;
        }
        t += 30U;
        next_object();
    }
    t += 60U;
    d7 &= 0xFFFF0000U;
    return false;
}

// 0x098822: the highest surface in the 256 pixels below D0/D1, which move there
void Terrain::highest_floor() {
    const auto keep = [&](u32 length) {
        sl(kPass, d0);
        sl(kPass + 4U, d1);
        sl(kPass + 8U, length);
        sl(kPass + 12U, a0);
    };
    t += 124U;
    d7 = kNone;
    keep(d7);
    sw(kBestSurface, 0U);
    first_object();
    d2 = 0U;
    d3 = 0xFF000000U;
    next_object();
    while (a1 != 0U && going()) {
        t += 22U;
        to_object();
        t += 166U;
        const u32 start = d1;
        sl(kCell, 0U);
        u32 gone = 0U;
        d2 = 0U;
        d3 = 0U - kCellSize;
        sb(kFalling, 0xFFU);
        const auto look = [&] {
            sl(kCell, d7);
            t += 34U;
            distance_y();
            t += 24U;
        };
        cell(high(d0), high(d1));
        t += 26U;
        pass_shape();
        look();
        bool found = d7 > kNone;
        if (!found) {
            t += 2U + 28U;
            d1 += d3;
            gone += d3;
            for (u32 left = 32U; ok; ) {
                t += 26U;
                cell(high(d0), high(d1));
                t += 26U;
                pass_shape();
                t += 26U;
                bool full = false;
                if (W(kShape) == 0x3CU) {
                    t += 2U + 18U;
                    full = low(d7) == 0x3CU;
                    if (!full) t += 2U;
                }
                if (!full) {
                    look();
                    found = d7 != kNone;
                    if (found) {
                        t += 2U;
                        break;
                    }
                }
                t += 52U;
                d1 += d3;
                gone += d3;
                if (--left == 0U) break;
                t += 2U;
            }
        }
        if (found) {
            t += 58U + 10U;
            ++d7;
            d1 += d7;
            d7 += gone;
            if (s(d7) >= s(L(kPass + 8U))) {
                t += 66U;
                sw(kBestSurface, W(kCell));
                keep(d7);
            }
        }
        t += 64U;
        d1 = start;
        d2 = 0U;
        d3 = 0xFF000000U;
        next_object();
    }
    t += 20U + 70U + 20U;
    d0 = L(kPass);
    d1 = L(kPass + 4U);
    d7 = L(kPass + 8U);
    a0 = L(kPass + 12U);
    if (high(d7) == 4U) {
        t += 2U + 20U + 44U;
        if (a0 != 0U) {
            t += 38U;
            d0 += L(a0 + 0x14U);
            d1 += L(a0 + 0x18U);
        }
        a0 = kScene;
        d0 -= L(a0 + 0x14U);
        d1 -= L(a0 + 0x18U);
    }
}

// --- The entries of actors ---

void Terrain::open_bounds() {
    t += 48U;
    sb(kEdges, 0U);
    sb(kThrough, 0U);
}

void Terrain::screen_bounds() {
    sb(kThrough, 0U);
    sb(kEdges, 0xFFU);
    t += 56U;
    u32 edges = 0x10C314U;                  // the first player's, or the second one's
    if (a6 != 0x101494U) {
        t += 2U + 24U;
        if (a6 == 0x10153CU) {
            edges = 0x10C318U;
        } else {                            // 0x0D43DE: whose vehicle is it?
            t += 2U + 34U;
            const u16 self = low(a6);
            if (self == W(0x10E882U)) {
                t += 48U + 2U + 12U;
            } else if (t += 26U; self == W(0x10E8A6U)) {
                t += 44U + 2U + 10U;
                edges = 0x10C318U;
            } else {
                t += 42U;
                edges = 0U;
            }
        }
    }
    t += edges != 0U ? 26U : 12U;
    const u32 from = edges != 0U ? L(edges) : 0x08ED2CU;
    sl(kScreenX, L(from));
    sl(kScreenW, L(from + 4U));
    t += 64U;
}

void Terrain::scan_registry() {
    const bool held = B(0x10C521U) != 0U;       // 0x0037EE, 0x098C3A
    t += 20U + 12U + 26U + 16U + 10U;
    if (held) {
        t += 22U + 2U + 20U;
        d7 &= 0xFFFF0000U;
        return;
    }
    t += 20U;
    const auto flag = [&](u32 actor, u8 bit) { sb(actor + 0x13U, B(actor + 0x13U) | bit); };
    const auto s16 = [](u32 value) { return static_cast<std::int16_t>(value); };
    d7 = 0U;
    for (u32 slot = 0x106386U; slot < 0x106406U && ok; slot += 8U) {
        t += 32U + 36U;
        const u32 other = L(slot);
        if (other == 0U) continue;
        t += 2U + 22U;
        if (B(other + 0x69U) != static_cast<u8>((slot - 0x106386U) / 8U)) continue;
        t += 2U + 84U;
        const u32 box = L(slot + 4U), frame = L(a6 + 0x38U);
        u32 dx = L(a6 + 0x30U), dy = L(a6 + 0x34U);
        if (frame != 0U) {
            t += 74U;
            dx += L(frame + 0x14U) - L(frame + 0x1CU);
            dy += L(frame + 0x18U) - L(frame + 0x20U);
        }
        u32 y = L(a6 + 0x40U), to_y = dy + y;
        t += 38U;
        if (s16(y) <= s16(to_y)) {          // the fraction decides, as in the original
            t += 8U;
            std::swap(y, to_y);
        }
        u32 other_y = L(other + 0x40U), other_was = L(other + 0x48U);
        t += 46U;
        if (s16(other_y) <= s16(other_was)) {
            t += 8U;
            std::swap(other_y, other_was);
        }
        const u32 foot = u32{W(box + 6U)} << 16U;
        other_y += foot;
        other_was += foot;
        t += 52U;
        if (s(y) < s(other_was)) continue;
        t += 2U + 44U;
        other_y += u32{W(box + 10U)} << 16U | W(box + 6U);      // the original leaves the other word in the low half
        if (s(to_y) >= s(other_y)) continue;
        t += 2U + 94U;
        u32 other_dx = L(other + 0x3CU) - L(other + 0x44U), apart = L(a6 + 0x3CU) - L(other + 0x3CU);
        if ((B(other + 0x13U) & 1U) != 0U) {
            t += 20U;
            dx = 0U - dx;
            apart = 0U - apart;
            other_dx = 0U - other_dx;
        }
        const u32 closing = other_dx - dx;
        t += 62U;
        const u16 left = W(box + 4U), width = W(box + 8U), middle = W(box + 2U);
        const auto beside = low(u32{high(dx + apart)} - left);
        if (beside >= width) continue;
        t += 2U + 22U;
        const u8 both = 0x18U;
        if (s16(beside) < s16(middle)) {
            t += 2U + 14U + 10U;
            if (s(closing) <= 0) {
                t += 82U;
                flag(a6, both);
                flag(other, both);
            }
        } else {
            t += 14U;
            if (s(closing) >= 0) {
                t += 82U;
                flag(a6, both);
                flag(other, both);
            }
        }
        t += 34U + 22U;
        const auto now = low(u32{high(apart)} - left);
        if (now < width) {
            t += 2U + 22U + 14U;
            if (s16(now) < s16(middle)) {
                t += 2U + 10U;
                if (s(other_dx) <= 0) {
                    t += 42U;
                    flag(other, both);
                }
            } else if (s(other_dx) >= 0) {
                t += 42U;
                flag(other, both);
            }
        }
        if (W(box) != 1U) continue;
        t += 2U + 72U;
        if (low(u32{high(L(a6 + 0x48U) - L(other + 0x48U))} - W(box + 6U)) < W(box + 10U)) continue;
        t += 6U;
        d7 = 0xFFFFFFFFU;
    }
    t += 18U;
}

// Bit 5 of +0x13: falls through thin platforms.
void Terrain::prepare(u8 snaps) {
    sb(kSnap, snaps);
    sl(kPassable, 0U);
    sb(kOneWay, (B(a6 + 0x13U) & 0x20U) != 0U ? 0U : 0xFFU);
}

void Terrain::actor_position() {
    d0 = L(a6 + 0x28U);
    d1 = L(a6 + 0x2CU);
    a0 = L(a6 + 0x38U);
}

// +0x13 bits 3 and 4: another actor is in the way to the right, or to the left.
void Terrain::unblocked_motion(bool both) {
    const auto blocked = [&](u8 bit, bool against) {
        const u8 flags = B(a6 + 0x13U);
        sb(a6 + 0x13U, static_cast<u8>(flags & ~bit));
        if ((flags & bit) == 0U) return;
        t += 2U + 14U;
        if (!against) return;
        t += both ? 10U : 6U;
        d2 = 0U;
        if (both) d3 = 0U;
    };
    blocked(8U, s(d2) >= 0);
    t += 30U;
    blocked(0x10U, s(d2) < 0);
}

// 0x099E04: drives the actor and takes over the result
void Terrain::drive_actor() {
    t += 126U + 256U;
    drive();
    sl(a6 + 0x28U, d0);
    sl(a6 + 0x2CU, d1);
    sl(a6 + 0x30U, d2);
    sl(a6 + 0x34U, d3);
    sl(a6 + 0x38U, a0);
    u32 flags = B(a6 + 0x13U) & 0x3FU, more = B(a6 + 0x14U) & 0xF8U;
    if ((d6 & 0x80U) != 0U) {
        t += 26U;
        more |= 0x80U;
        sb(a6 + 0x58U, 0x0FU);
    }
    t += 2U * static_cast<u32>(std::popcount(d6 & 0x1FU));
    flags |= (d6 & 1U) << 6U | (d6 & 2U) << 6U;
    more |= (d6 & 4U) >> 2U | (d6 & 8U) >> 1U | (d6 & 0x10U) >> 3U;
    sb(a6 + 0x13U, static_cast<u8>(flags));
    sb(a6 + 0x14U, static_cast<u8>(more));
    sw(a6 + 0x6AU, static_cast<u16>(d7 >> 8U));
    refresh();
    if ((B(a6 + 0x13U) & 0x40U) != 0U) {
        t += 22U;
        sprite_depth();
    }
    t += 36U;
}

void Terrain::stand() {
    t += 278U;
    open_bounds();
    prepare(0U);
    actor_position();
    d2 = d3 = 0U;
    const u32 dx = L(a6 + 0x30U), dy = L(a6 + 0x34U);
    drive_actor();
    sl(a6 + 0x30U, dx);
    sl(a6 + 0x34U, dy);
}

namespace {
constexpr u32 kEntryCycles = 158U;          // 0x099DC2, up to the branch behind the first BCLR
}

void Terrain::collide() {
    t += 30U + kEntryCycles;
    open_bounds();
    prepare(0U);
    actor_position();
    d2 = L(a6 + 0x30U);
    d3 = L(a6 + 0x34U);
    unblocked_motion(false);
    drive_actor();
}

void Terrain::drop() {
    t += 50U + kEntryCycles;
    open_bounds();
    sb(kThrough, 0xFFU);
    prepare(0U);
    actor_position();
    d2 = L(a6 + 0x30U);
    d3 = L(a6 + 0x34U);
    unblocked_motion(false);
    drive_actor();
}

void Terrain::collide_on_screen() {
    screen_bounds();
    scan_registry();
    t += 54U;
    if ((d7 & 0x8000U) != 0U) {             // stands on another actor's head
        t += 2U + 26U;
        if ((B(a6 + 0x14U) & 0x80U) == 0U) {
            t += 2U + 74U;
            sl(a6 + 0x34U, 0x60000U);
            const u8 flags = B(a6 + 0x13U);
            sb(a6 + 0x13U, static_cast<u8>(flags & 0xE7U));
            if ((flags & 8U) != 0U) {
                const u32 dx = L(a6 + 0x30U);
                t += 2U + 44U + 34U;
                u32 push = 0x40000U;
                if (s(0U - dx) < 0) {
                    t += 8U;
                    push = 0U - push;
                }
                sl(a6 + 0x30U, push + asr(0U - dx, 1));
            }
        }
    }
    t += kEntryCycles;
    prepare(0U);
    actor_position();
    d2 = L(a6 + 0x30U);
    d3 = L(a6 + 0x34U);
    unblocked_motion(false);
    drive_actor();
}

// P2 0x2E0522: MULS takes two cycles for every change between neighbouring bits of its source.
void Terrain::project_speed() {
    const auto multiply = [&](u16 by, u32 value) {
        t += 2U * static_cast<u32>(std::popcount(static_cast<u16>(by ^ (by << 1U))));
        return signed_word(low(value)) * signed_word(by);
    };
    t += 190U;
    const u32 at = 0x2E0086U + (low(d1) >> 8U) * 2U, length = asr(d0, 8);
    d1 = multiply(W(at), length);
    d0 = multiply(W(at + 0x80U), length);
}

// 0x099F06: along the ground
void Terrain::slide_from_surface() {
    prepare(0xFFU);
    actor_position();
    t += 158U;
    surface_below();
    if (++d6 != 0U) {
        t += 2U + 30U;
        d2 = L(a6 + 0x60U);
        d3 = 0U;
    } else {
        t += 26U;
        const u8 flags = B(a6 + 0x14U);
        if ((flags & 0x10U) != 0U) {
            t += 24U;
            sl(kPassable, 0xFFFFFFFEU);
        } else {
            t += 2U + 26U + 10U;
            if ((flags & 0x20U) == 0U) {
                t += 40U;
                sl(kPassable, L(0x099E9AU + signed_word(d5)));
            }
        }
        t += 54U;
        d0 = L(a6 + 0x60U);
        d1 = low(d7);
        project_speed();
        d3 = 0U - d0;
        d2 = d1;
    }
    actor_position();
    t += 78U;
    unblocked_motion(true);
    t += 44U + 16U;
    drive_actor();
    if (high(d7) != 6U) return;
    t += 2U + 46U;
    const u16 half = static_cast<u16>((W(a6 + 0x28U) & 7U) >> 1U);
    const u16 depth = W(a6 + 0x40U);
    if (((low(d7) - 0x4000U) & 0x8000U) != 0U) {
        t += 16U;
        sw(a6 + 0x40U, static_cast<u16>(depth + half));
    } else {
        t += 28U;
        sw(a6 + 0x40U, static_cast<u16>(depth - half));
    }
}

void Terrain::slide() {
    t += 30U;
    open_bounds();
    slide_from_surface();
}

void Terrain::slide_on_screen() {
    t += 116U;
    const u32 dx = L(a6 + 0x30U);
    sl(a6 + 0x30U, L(a6 + 0x60U));
    scan_registry();
    sl(a6 + 0x30U, dx);
    screen_bounds();
    slide_from_surface();
}

void Terrain::snap(bool on_screen) {
    if (on_screen) {
        t += 30U;
        screen_bounds();
    } else {
        t += 20U;
        open_bounds();
    }
    t += 256U;
    prepare(0U);
    actor_position();
    highest_floor();
    sl(a6 + 0x28U, d0);
    sl(a6 + 0x2CU, d1);
    sl(a6 + 0x30U, 0U);
    sl(a6 + 0x34U, 0U);
    sl(a6 + 0x38U, a0);
    refresh();
    sb(a6 + 0x13U, B(a6 + 0x13U) | 0x40U);
}

// --- Probes ---

bool Terrain::ledge(u16 dx) {
    t += 220U;
    open_bounds();
    prepare(0xFFU);
    actor_position();
    const u32 way = u32{dx} << 16U;
    d2 = way;
    d3 = 0U;
    drive();
    if ((d6 & 1U) != 0U) {
        t += 38U;
        return true;
    }
    t += 18U + 56U + 36U;
    d2 = 0U;
    d3 = way;
    if (s(d3) >= 0) {
        t += 8U;
        d3 = 0U - d3;
    }
    d3 -= kCellSize;
    drive();
    if ((d6 & 1U) == 0U) return false;
    t += 2U;
    return true;
}

void Terrain::between(u16 x, u16 y, u16 to_x, u16 to_y) {
    t += 196U;
    open_bounds();
    prepare(0U);
    actor_position();
    d0 += u32{x} << 16U;
    d1 += u32{y} << 16U;
    d2 = u32{low(u32{to_x} - x)} << 16U;
    d3 = u32{low(u32{to_y} - y)} << 16U;
    drive();
}

bool Terrain::wall_beside(u16 dx, u16 dy) {
    t += 204U + 36U;
    open_bounds();
    prepare(0U);
    actor_position();
    d2 = u32{dx} << 16U;
    d3 = u32{dy} << 16U;
    drive();
    if ((d6 & 2U) == 0U) return false;
    t += 2U;
    return true;
}

bool Terrain::floor_below(u16 dy) {
    t += 180U + 64U;
    open_bounds();
    prepare(0U);
    actor_position();
    d2 = 0U;
    d3 = u32{dy} << 16U;
    u32 start = d1;
    if (a0 != 0U) {
        t += 20U;
        start += L(a0 + 0x18U);
    }
    drive();
    if ((d6 & 1U) == 0U) {
        t += 36U;
        d0 = start;
        return false;
    }
    t += 2U + 20U + 52U;
    if (a0 != 0U) {
        t += 20U;
        d1 += L(a0 + 0x18U);
    }
    d1 = swapped(d1 - start);
    d0 = with_low(start, low(d1));
    return true;
}

bool Terrain::occupied_at(u16 dx, u16 dy) {
    t += 160U;
    open_bounds();
    prepare(0U);
    d0 = u32{low(u32{dx} + W(a6 + 0x28U))} << 16U;
    d1 = u32{low(u32{dy} + W(a6 + 0x2CU))} << 16U;
    a0 = L(a6 + 0x38U);
    return occupied();
}

void Terrain::place_child(u32 child, u8 through, u16 dx, u16 dy) {
    t += 264U;
    open_bounds();
    prepare(0U);
    sb(kOneWay, through == 0U ? 0xFFU : 0U);
    actor_position();
    d2 = u32{dx} << 16U;
    d3 = u32{dy} << 16U;
    drive();
    sl(child + 0x28U, d0);
    sl(child + 0x2CU, d1);
    sl(child + 0x38U, a0);
    a1 = a0;
    a0 = child;
    d6 = (d6 & 0xFFFFFF00U) | (d6 & 0x15U);
}

// --- To a floor at the side ---

// Seven probes, 3 pixels apart, must find it: first to the left as far as screen X 0x1C, then to the right as far as 0x123.
bool Terrain::floor_beside(u16 reach) {
    const u32 place = a6 + 0x28U;
    const u16 start = W(place), down = static_cast<u16>(0U - reach);
    t += 60U;
    for (const bool left : {true, false}) {
        sw(place, static_cast<u16>(left ? start + 9U : start));
        for (u32 hits = 0U; ok; ) {
            t += 46U;
            refresh();
            if (((W(a6 + 0x3CU) - (left ? 0x1CU : 0x124U)) & 0x8000U) != 0U == left) break;
            t += 2U + 40U;
            if (floor_below(down)) {
                t += 2U + 42U;
                if (++hits >= 7U) {
                    t += 2U + 30U + 44U;
                    sw(place, static_cast<u16>(W(place) + (left ? 9U : 0xFFF7U)));
                    return true;
                }
                t += 10U;
            } else {
                t += 16U;
                hits = 0U;
            }
            t += 26U;
            sw(place, static_cast<u16>(W(place) + (left ? 0xFFFDU : 3U)));
        }
        t += left ? 32U : 60U;
    }
    sw(place, start);
    return false;
}

// --- Vehicles ---

namespace {
constexpr u32 kRecord = 0x10C522U, kOnGround = 0x10C526U;
constexpr u32 kFrontX = 0x10C528U, kFrontY = 0x10C52CU, kRearX = 0x10C530U, kRearY = 0x10C534U;    // pushes on the wheels
constexpr u32 kAhead = 0x170000U, kBehind = 0xFFE90000U;                // the wheels are 23 pixels from the middle
constexpr u16 kSteepest = 0x2000U, kSteepestBack = 0xE000U;
}

// P2 0x2E053E: the angle of the way D0.w/D1.w, in 256ths of a turn -> D0
void Terrain::angle_of_way() {
    const auto half = [&](u32 value, u8& sign) {
        const u16 word = static_cast<u16>(asr(signed_word(low(value)), 1));
        sign = (word & 0x8000U) != 0U ? 0xFFU : 0U;
        t += sign & 2U;
        return u32{static_cast<u8>(word ^ sign)};
    };
    u8 left = 0U, up = 0U;
    t += 54U;
    const u32 x = half(d0, left), y = half(d1, up);
    constexpr u32 logarithms = 0x2E0306U, angles = logarithms + 0x100U;
    u8 angle = 0U;
    if (x == 0U) {
        t += 16U;
        angle = 0x40U;
    } else if (t += 14U; y == 0U) {
        t += 16U;
    } else {
        const u8 of_y = B(logarithms + y), of_x = B(logarithms + x);
        const u8 ratio = static_cast<u8>(of_y - of_x);
        t += 46U;
        if (of_y < of_x) {
            t += 34U;
            angle = B(angles + ratio);
        } else {
            t += 38U;
            angle = static_cast<u8>(0x40U - B(angles + (~ratio & 0xFFU)));
        }
    }
    t += 40U;
    up ^= left;
    d0 = static_cast<u8>(static_cast<u8>(angle ^ up) - up + (left & 0x80U));
}

// 0x09A3A8: the angle of the way D0/D1 -> +0x8E
void Terrain::aim(u32 w) {
    const auto pixels = [&](u32 value) {
        t += 32U;
        const u16 word = high(value << 3U);
        if ((word & 0x8000U) == 0U) return u32{word};
        t += 6U;
        return u32{low(word - 2U)};
    };
    d0 = pixels(d0);
    d1 = pixels(d1);
    t += 58U;
    angle_of_way();
    sw(w + 0x8EU, static_cast<u16>(d0 << 8U));
}

// 0x09A3CA: turns the hull (+0x6C) towards +0x8E, by a rate +0x6E that grows with the speed
void Terrain::steer(u32 w) {
    const auto negative = [](u32 word) { return (word & 0x8000U) != 0U; };
    const u16 was = W(w + 0x6EU);
    u16 turn = static_cast<u16>(was - (signed_word(was) >> 8U));
    u16 rate = high(L(w + 0x60U) << 4U);
    t += 104U + 34U;
    if (negative(rate)) {
        t += 6U;
        rate = static_cast<u16>(0U - rate);
    }
    rate = static_cast<u16>(rate + 0xA0U);
    u16 angle = W(w + 0x6CU);
    const u16 gap = static_cast<u16>(W(w + 0x8EU) - angle);
    t += 14U + 14U;
    if (negative(gap)) {
        turn = static_cast<u16>(turn - rate);
        if (!negative(turn)) {
            t += 6U;
            turn = 0U;
        }
        if (negative(u32{turn} - gap)) {
            t += 6U;
            turn = gap;
        }
    } else {
        t += 2U + 10U;
        turn = static_cast<u16>(turn + rate);
        if (negative(turn)) {
            t += 6U;
            turn = 0U;
        }
        if (!negative(u32{turn} - gap)) {
            t += 6U;
            turn = gap;
        }
    }
    angle = static_cast<u16>(angle + turn);
    t += 22U;
    if (s(signed_word(angle)) > 0x2000) {
        t += 24U;
        angle = kSteepest;
        turn = 0U;
    } else {
        t += 18U;
        if (s(signed_word(angle)) < -0x2000) {
            t += 14U;
            angle = kSteepestBack;
            turn = 0U;
        }
    }
    t += 40U;
    sw(w + 0x6EU, turn);
    sw(w + 0x6CU, angle);
}

// 0x09A34C: from the hull's middle to the wheel's last place D2/D3, and from there to the middle plus D0/D1
void Terrain::sweep_wheel(u32 w) {
    const u32 to_x = d0, to_y = d1;
    const auto world = [&] {
        if (a0 == 0U) return;
        t += 38U;
        d0 += L(a0 + 0x14U);
        d1 += L(a0 + 0x18U);
    };
    t += 124U;
    d0 = L(w + 0x3CU);
    d1 = L(w + 0x40U);
    d2 -= d0;
    d3 -= d1;
    a0 = 0U;
    drive();
    world();
    t += 132U;
    d2 = to_x + L(w + 0x3CU) - d0;
    d3 = to_y + L(w + 0x40U) - d1;
    a0 = 0U;
    drive();
    world();
    t += 24U;
    d7 = with_low(d7, static_cast<u16>(low(d7) - 0x4000U));
}

void Terrain::vehicle(u32 w, bool grounded, bool on_screen) {
    const auto negative = [](u32 word) { return (word & 0x8000U) != 0U; };
    const auto add = [&](u32 at, u32 value) { sl(at, L(at) + value); };
    const auto set_bits = [&](u32 at, u8 bits) { sb(at, B(at) | bits); };
    const auto clear_bits = [&](u32 at, u8 bits) { sb(at, static_cast<u8>(B(at) & ~bits)); };
    const u32 body = a6;
    if (!usable(w) || (w < body + 0x94U && body < w + 0x94U)) {
        ok = false;
        return;
    }
    sl(kRecord, w);
    if (on_screen) {
        t += 66U;
        screen_bounds();
        scan_registry();
    } else {
        t += grounded ? 46U : 36U;
        open_bounds();
    }
    sb(kOnGround, grounded ? 0xFFU : 0U);
    if (grounded) {
        t += 44U;
        sl(body + 0x30U, L(body + 0x60U));
    } else {
        t += 54U;
        sl(body + 0x60U, L(body + 0x30U));
    }
    const u32 wanted = L(body + 0x60U);
    const auto blocked = [&](u8 bit, bool backwards) {
        const u8 flags = B(body + 0x13U);
        sb(body + 0x13U, static_cast<u8>(flags & ~bit));
        if ((flags & bit) == 0U) return;
        t += 2U + 26U;
        if (s(L(body + 0x60U)) < 0 != backwards) return;
        t += 26U;
        sl(body + 0x60U, 0U);
    };
    t += 54U + 30U;
    blocked(8U, false);
    blocked(0x10U, true);
    for (const u32 at : {kFrontX, kFrontY, kRearX, kRearY, kPassable}) sl(at, 0U);
    sb(kOneWay, 0xFFU);
    actor_position();
    t += 198U;
    surface_below();
    if (const u8 flags = B(body + 0x14U); (flags & 0x10U) != 0U) {
        t += 24U;
        sl(kPassable, 0xFFFFFFFEU);
    } else {
        t += 2U + 26U + 10U;
        if ((flags & 0x20U) == 0U) {
            t += 40U;
            sl(kPassable, L(0x099E9AU + signed_word(d5)));
        }
    }

    // 0x09A532: the record moves with the body, in the world's frame.
    a6 = w;
    d0 = L(body + 0x28U);
    d1 = L(body + 0x2CU);
    d2 = L(body + 0x30U);
    d3 = L(body + 0x34U);
    a0 = L(body + 0x38U);
    t += 110U + 194U;
    if (grounded) {
        t += 10U;
        d2 = d3 = 0U;
    }
    a1 = 0U;
    rebase();
    sl(w + 0x28U, d0);
    sl(w + 0x2CU, d1);
    sl(w + 0x30U, d2);
    sl(w + 0x34U, d3);
    sl(w + 0x38U, 0U);
    refresh();
    sb(w + 0x13U, B(body + 0x13U));
    sb(w + 0x14U, B(body + 0x14U));
    const u32 speed = L(body + 0x60U);
    sl(w + 0x60U, speed);
    if (W(w + 0x88U) != 0U) {
        t += 74U;
        add(w + 0x8AU, 0x8000U);
        sl(w + 0x34U, L(w + 0x34U) - L(w + 0x8AU));
    }

    const auto keep = [&] {         // 0x09A866: turns towards the ground's angle
        t += 48U;
        sw(w + 0x8EU, W(w + 0x86U));
        steer(w);
    };
    const auto polar = [&](u32 length, u16 angle) {
        d0 = length;
        d1 = angle;
        project_speed();
    };
    // What the end of the hull's arm lacks to the point where the wheel touched
    const auto push = [&](u32 point, u32 sum) {
        add(sum, d0 + L(w + point) - L(w + 0x3CU));
        add(sum + 4U, d1 + L(w + point + 4U) - L(w + 0x40U));
    };
    const bool front = (B(w + 0x90U) & 5U) != 0U, rear = (B(w + 0x91U) & 5U) != 0U;
    t += 66U + (front ? 2U : 0U) + (rear ? 2U : 0U);
    if (!front && !rear) {
        t += 2U + 50U;
        sw(w + 0x70U, W(w + 0x86U));
        if ((B(w + 0x92U) & 5U) != 0U) {
            keep();
        } else {
            t += 2U + 28U;
            steer(w);
        }
    } else if (front && rear) {
        t += 20U + 152U;
        d0 = L(w + 0x72U) - L(w + 0x7AU);
        d1 = L(w + 0x76U) - L(w + 0x7EU);
        aim(w);
        const u16 front_angle = W(w + 0x82U), rear_angle = W(w + 0x84U);
        if (!negative(u32{front_angle} - rear_angle - 0x1000U)) {
            t += 2U + 26U;
            if (speed != 0U) {
                t += 2U + (s(speed) < 0 ? 30U : 42U);
                sw(w + 0x8EU, s(speed) < 0 ? rear_angle : front_angle);
            }
        }
        t += 76U;
        steer(w);
        sw(w + 0x70U, W(w + 0x6CU));
        const u16 spread = static_cast<u16>(front_angle - rear_angle);
        if (negative(spread)) {
            t += 2U + 346U;
            polar(kAhead, W(w + 0x6EU));        // a long is read at +0x6C: the angle is the rate behind it
            push(0x7AU, kRearX);
            polar(kBehind, W(w + 0x6EU));
            push(0x72U, kRearX);
        } else {
            t += 158U;
            polar(0x10000U, static_cast<u16>((spread >> 1U) + rear_angle - 0x4000U));
            add(kFrontX, d0);
            add(kFrontY, d1);
            add(kRearX, d0);
            add(kRearY, d1);
        }
    } else {
        // One wheel touches.
        const u32 point = front ? 0x72U : 0x7AU, own = W(w + (front ? 0x82U : 0x84U));
        const bool driving = front ? s(speed) > 0 : s(speed) < 0;
        const u16 steepest = front ? kSteepest : kSteepestBack;
        t += 18U + 20U + (front ? 0U : 18U) + 46U;
        sw(w + 0x70U, static_cast<u16>(own));
        bool done = false;
        if (driving) {
            t += 2U + 26U;
            if ((B(w + 0x92U) & 4U) != 0U) {
                keep();
                done = true;
            } else {
                t += 32U;
                sw(w + 0x8EU, static_cast<u16>(own));
            }
        } else {
            t += 42U;
            sw(w + 0x8EU, steepest);
            if (W(w + 0x6CU) == steepest) {     // over the edge
                t += 84U;
                sl(w + point, L(w + 0x3CU));
                sl(w + point + 4U, L(w + 0x40U));
                sw(w + 0x34U, static_cast<u16>(W(w + 0x34U) - 1U));
                done = true;
            }
        }
        if (!done) {
            t += 30U;
            if ((B(w + 0x92U) & 5U) != 0U) {
                const u32 hull = W(w + 0x86U);
                t += 2U + 34U;
                if (!negative(front ? hull - own : own - hull)) {
                    keep();
                } else {
                    t += 2U + 290U;
                    d0 = L(w + point) - L(w + 0x3CU);
                    d1 = L(w + point + 4U) - L(w + 0x40U);
                    if (!front) {
                        d0 = 0U - d0;
                        d1 = 0U - d1;
                    }
                    aim(w);
                    steer(w);
                    polar(front ? kBehind : kAhead, W(w + 0x6CU));
                    push(point, front ? kFrontX : kRearX);
                }
            } else {
                t += 192U;
                steer(w);
                polar(front ? kAhead : kBehind, W(w + 0x6CU));
                sl(w + 0x30U, L(w + 0x30U) - (d0 - L(w + point) + L(w + 0x3CU)));
                sl(w + 0x34U, L(w + 0x34U) - (d1 - L(w + point + 4U) + L(w + 0x40U)));
            }
        }
    }

    // 0x09A874: drives along the surface +0x70.
    t += 22U;
    if (grounded) {
        t += 2U + 118U;
        polar(speed, W(w + 0x70U));
        add(w + 0x30U, d0);
        add(w + 0x34U, d1);
        if (W(w + 0x88U) != 0U) {
            t += 2U + 36U;
            const u32 half = asr(d0, 1);
            if (s(speed) < 0) {
                t += 2U + 10U + 24U;
                add(kRearY, half);
            } else if (speed != 0U) {
                t += 2U + 12U + 34U;
                add(kFrontY, 0U - half);
            }
        }
    }

    // 0x09A8B4: the wheels go where the hull puts them. The one that leads may rest on slopes that the body passes.
    sb(kSnap, 0U);
    const u8 edge = B(kNoEdgeX);
    const u32 passable = L(kPassable);
    sb(kNoEdgeX, 0xFFU);
    t += 98U + 62U + 78U;
    for (const bool first : {true, false}) {
        const u32 point = first ? 0x72U : 0x7AU, status = first ? 0x90U : 0x91U, sum = first ? kFrontX : kRearX;
        sl(kPassable, passable);
        if (first ? s(speed) > 0 : s(speed) < 0) {
            t += 2U + 44U + 10U;
            if (((B(w + 0x92U) | B(w + status)) & 0x20U) != 0U) {
                t += 58U;
                sl(w + point, L(w + 0x3CU));
                sl(w + point + 4U, L(w + 0x40U));
            }
        } else {
            t += 24U;
            sl(kPassable, 0xFFFFFFFEU);
        }
        t += 230U;
        polar(first ? kAhead : kBehind, W(w + 0x6CU));
        d0 += L(sum) + L(w + 0x30U);
        d1 += L(sum + 4U) + L(w + 0x34U);
        d2 = L(w + point);
        d3 = L(w + point + 4U);
        sweep_wheel(w);
        sl(w + point, d0);
        sl(w + point + 4U, d1);
        sb(w + status, static_cast<u8>(d6));
        u16 angle = low(d7);
        if ((d6 & 4U) != 0U) {
            t += 2U + 26U;
            if (speed != 0U) {
                t += 2U + (s(speed) < 0 ? 18U : 30U);
                angle = s(speed) < 0 ? kSteepestBack : kSteepest;
            }
        }
        sw(w + (first ? 0x82U : 0x84U), angle);
    }
    sl(kPassable, passable);
    sb(kNoEdgeX, edge);
    if ((B(w + 0x13U) & 0x40U) == 0U) {     // a fall onto one wheel turns the hull
        const u32 fall = asr(L(w + 0x34U), 7);
        t += 2U + 68U + 30U;
        if ((B(w + 0x90U) & 5U) != 0U) {
            t += 18U;
            sw(w + 0x6EU, static_cast<u16>(W(w + 0x6EU) - fall));
        }
        if ((B(w + 0x91U) & 5U) != 0U) {
            t += 18U;
            sw(w + 0x6EU, static_cast<u16>(W(w + 0x6EU) + fall));
        }
    }

    // 0x09AA1A: the body goes to the middle between them.
    a6 = body;
    clear_bits(body + 0x13U, 0xC0U);
    clear_bits(body + 0x14U, 7U);
    sb(kSnap, 0U);
    d0 = L(body + 0x3CU);
    d1 = L(body + 0x40U);
    d2 = asr(L(w + 0x72U) + L(w + 0x7AU), 1) - d0;
    d3 = asr(L(w + 0x76U) + L(w + 0x7EU), 1) - d1;
    t += 326U + 142U;
    if (((B(w + 0x90U) | B(w + 0x91U)) & 0x20U) != 0U) {
        t += 22U;
        sb(kSnap, B(kOnGround));
    }
    a0 = 0U;
    drive();
    sl(body + 0x28U, d0);
    sl(body + 0x2CU, d1);
    sl(body + 0x38U, a0);
    u8 contact = static_cast<u8>(d6);
    sb(w + 0x92U, contact);
    d7 = with_low(d7, static_cast<u16>(low(d7) - 0x4000U));
    const u32 leading = s(speed) < 0 ? 0x91U : 0x90U;
    if (speed != 0U) {
        t += 2U + (s(speed) < 0 ? 10U : 22U) + 20U + 20U;
        if ((contact & 0x20U) != 0U) {
            t += 22U;
            clear_bits(w + leading, 1U);
        }
        if ((contact & 4U) != 0U) {
            t += 20U;
            d7 = with_low(d7, s(speed) < 0 ? kSteepestBack : kSteepest);
            contact |= 1U;
        }
    }
    t += 94U;
    sw(w + 0x86U, low(d7));
    sw(body + 0x6AU, static_cast<u16>(d7 >> 8U));
    const u8 wheels = B(w + 0x91U) | B(w + 0x90U);
    if (((contact | wheels) & 1U) != 0U) {
        t += 2U + 70U;
        set_bits(body + 0x13U, 0x40U);
        sl(w + 0x8AU, 0U);
        sw(w + 0x88U, 0U);
    } else if (t += 22U; !grounded) {
        t += 2U + 26U;
        sw(w + 0x88U, 0U);
    } else if (const u16 left = W(w + 0x88U); left == 0U) {     // five more frames still count as standing
        t += 24U + 46U;
        sw(w + 0x88U, 5U);
        set_bits(body + 0x13U, 0x40U);
    } else {
        t += 22U + 26U;
        sw(w + 0x88U, static_cast<u16>(left - 1U));
        if (left != 1U) {
            t += 22U;
            set_bits(body + 0x13U, 0x40U);
        }
    }
    t += 20U + 26U;
    if ((wheels & 2U) != 0U) {
        t += 22U;
        set_bits(body + 0x13U, 0x80U);
    }
    if (speed != 0U) {
        t += 2U + 26U + (s(speed) < 0 ? 10U : 22U);
        if ((B(w + leading) & 4U) != 0U) {
            t += 22U;
            set_bits(body + 0x14U, 1U);
        }
    }
    t += 104U;
    d0 = W(w + 0x6CU);
    refresh();
    sprite_depth();
    sl(body + 0x60U, wanted);
}

// --- Motion ---

// 0x002EDA: world position of a node from its frame; the last one only once per frame
void Terrain::refresh_node(u32 node) {
    const u32 was_x = L(node + 0x14U), was_y = L(node + 0x18U), frame = L(node + 0x10U);
    u32 x = L(node), y = L(node + 4U);
    u8 carry = 0U;
    t += 112U + 74U;
    if (frame != 0U) {
        t += 86U;
        const u32 fx = L(frame + 0x14U), fy = L(frame + 0x18U);
        carry = static_cast<u8>((u32{low(y)} + low(fy)) >> 16U << 1U | (u32{low(x)} + low(fx)) >> 16U | B(frame + 0x25U));
        x += fx;
        y += fy;
    }
    sb(node + 0x25U, carry);
    sl(node + 0x14U, x);
    sl(node + 0x18U, y);
    const u8 clock = B(0x105B0AU), stamp = B(node + 0x24U);
    if (stamp == 0U) {
        t += 58U;
        sb(node + 0x24U, clock);
        sl(node + 0x1CU, x);
        sl(node + 0x20U, y);
        return;
    }
    t += 14U + 16U;
    if (stamp == clock) return;
    t += 42U;
    sb(node + 0x24U, clock);
    sl(node + 0x1CU, was_x);
    sl(node + 0x20U, was_y);
}

void Terrain::sprite_depth() {
    const u16 base = W(a6 + 0x64U);
    t += 58U;
    if ((base & 0xF000U) != 0x8000U) return;
    t += 30U;
    sw(a6 + 0x1EU, static_cast<u16>(base - W(a6 + 0x40U)));
}

}  // namespace mslug2::recomp::detail
