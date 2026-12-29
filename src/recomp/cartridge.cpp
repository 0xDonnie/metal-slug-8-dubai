#include "mslug2/recomp/cartridge.h"

namespace mslug2::recomp {

std::optional<ObjectAllocationPlan> plan_object_allocation(ObjectAllocationInput input) noexcept {
    ObjectAllocationPlan result{};
    result.d0=input.d0; result.d7=input.d7; result.a1=input.parent; result.a5=0x108000;
    if (static_cast<std::uint16_t>(input.d0)>=input.available) {
        result.a0=0x1015e4; result.d7&=0xffffff00U; return result;
    }
    const auto valid=[](std::uint32_t p) { return p>=0x100000U && (p&1U)==0 && p<=0x10ff99U; };
    if (!valid(input.parent) || !valid(input.free_head) || !valid(input.parent_next)) return std::nullopt;
    const auto overlap=[](std::uint32_t a,std::uint32_t b) {
        return static_cast<std::uint64_t>(a)<static_cast<std::uint64_t>(b)+0x67U &&
               static_cast<std::uint64_t>(b)<static_cast<std::uint64_t>(a)+0x67U;
    };
    const auto global_overlap=[](std::uint32_t p) {
        return static_cast<std::uint64_t>(p)<0x105ad2ULL && static_cast<std::uint64_t>(p)+0x67U>0x105accULL;
    };
    if (overlap(input.free_head,input.parent) || overlap(input.free_head,input.parent_next) ||
        (input.parent!=input.parent_next && overlap(input.parent,input.parent_next)) || global_overlap(input.parent) ||
        global_overlap(input.free_head) || global_overlap(input.parent_next)) return std::nullopt;
    const auto child=input.free_head;
    const auto priority=static_cast<std::uint16_t>(input.parent_priority+1U);
    result.d0=(input.d0&0xffff0000U)|priority; result.a0=child; result.a1=input.parent_next; result.carry=true;
    result.writes={{{0x105acc,input.free_next,4},{0x105ad0,static_cast<std::uint16_t>(input.available-1U),2},
        {child+0x0c,input.parent,4},{child+0x10,priority,2},{child+0x04,input.parent,4},
        {child+0x08,input.parent_next,4},{input.parent_next+0x04,child,4},{input.parent+0x08,child,4},
        {child,input.handler,4},{child+0x66,input.parent_field_66,1}}};
    result.write_count=10;
    return result;
}

std::optional<ObjectAllocationPlan> allocate_object_in_work_ram(CartridgeRam& ram,
    std::uint32_t d0, std::uint32_t d7, std::uint32_t handler, std::uint32_t parent) noexcept {
    const auto read16=[&](std::size_t offset) {
        return static_cast<std::uint16_t>((static_cast<std::uint16_t>(ram.bytes[offset])<<8)|ram.bytes[offset+1]);
    };
    const auto read32=[&](std::size_t offset) {
        return (static_cast<std::uint32_t>(ram.bytes[offset])<<24)|(static_cast<std::uint32_t>(ram.bytes[offset+1])<<16)|
               (static_cast<std::uint32_t>(ram.bytes[offset+2])<<8)|ram.bytes[offset+3];
    };
    ObjectAllocationInput input{}; input.d0=d0; input.d7=d7; input.handler=handler; input.parent=parent;
    input.available=read16(0x5ad0);
    if (static_cast<std::uint16_t>(d0)<input.available) {
        const auto valid=[](std::uint32_t p) { return p>=0x100000U && (p&1U)==0 && p<=0x10ff99U; };
        input.free_head=read32(0x5acc);
        if (!valid(parent) || !valid(input.free_head)) return std::nullopt;
        const auto parent_offset=static_cast<std::size_t>(parent-0x100000U);
        const auto child_offset=static_cast<std::size_t>(input.free_head-0x100000U);
        input.free_next=read32(child_offset+8); input.parent_next=read32(parent_offset+8);
        input.parent_priority=read16(parent_offset+0x10); input.parent_field_66=ram.bytes[parent_offset+0x66];
    }
    const auto plan=plan_object_allocation(input);
    if (!plan) return std::nullopt;
    ram.cycles += plan->carry ? 38U + (input.free_head == 0U ? 76U : 78U + 16U) + 200U : 40U + 28U;
    for (std::size_t i=0;i<plan->write_count;++i) {
        const auto& write=plan->writes[i];
        if (write.address<0x100000U || static_cast<std::uint64_t>(write.address-0x100000U)+write.width>ram.bytes.size())
            return std::nullopt;
    }
    for (std::size_t i=0;i<plan->write_count;++i) {
        const auto& write=plan->writes[i]; const auto offset=static_cast<std::size_t>(write.address-0x100000U);
        for (std::size_t j=0;j<write.width;++j)
            ram.bytes[offset+j]=static_cast<std::uint8_t>(write.value>>(8U*(write.width-1U-j)));
    }
    return plan;
}

void coin_sound_entry(CartridgeRam& ram) noexcept {
    ram.bytes[0xF002] = 0xFF;
}

void demo_end_entry(CartridgeRam&) noexcept {
}

SoundDispatch dispatch_sound(CartridgeRam& ram, std::uint8_t sound_status) noexcept {
    auto& bytes = ram.bytes;
    const auto read_word = [&](std::size_t offset) {
        return static_cast<std::uint16_t>((static_cast<std::uint16_t>(bytes[offset]) << 8) | bytes[offset + 1]);
    };
    const std::uint16_t read_index = read_word(0x5AF8);
    const std::uint16_t write_index = read_word(0x5AFA);
    const bool coin_request = (bytes[0xF002] & 0x80) != 0;
    if (!coin_request && read_index != write_index && read_index >= 32) return {false, std::nullopt};

    bytes[0x5AFD] = sound_status;
    bytes[0xF002] &= 0x7F;
    if (coin_request) return {true, std::uint8_t{0x0F}};
    if (read_index == write_index) return {true, std::nullopt};

    const auto command = bytes[0x5AD8 + read_index];
    const auto next = static_cast<std::uint16_t>((read_index + 1) & 0x1F);
    bytes[0x5AF8] = static_cast<std::uint8_t>(next >> 8);
    bytes[0x5AF9] = static_cast<std::uint8_t>(next);
    return {true, command};
}

QueueResult enqueue_sound(CartridgeRam& ram, std::uint8_t command) noexcept {
    auto& b = ram.bytes;
    if (command < 0x20 && command == b[0x5AFC]) return QueueResult::duplicate;
    const auto read_index = static_cast<std::uint16_t>((static_cast<std::uint16_t>(b[0x5AF8]) << 8) | b[0x5AF9]);
    const auto write_index = static_cast<std::uint16_t>((static_cast<std::uint16_t>(b[0x5AFA]) << 8) | b[0x5AFB]);
    if (write_index >= 32) return QueueResult::invalid_index;
    if (command < 0x20) b[0x5AFC] = command;
    b[0x5AD8 + write_index] = command;
    const auto next = static_cast<std::uint16_t>((write_index + 1) & 0x1F);
    if (next == read_index) {
        b[0x5AFC] = 0xFF;
        return QueueResult::full;
    }
    b[0x5AFA] = static_cast<std::uint8_t>(next >> 8);
    b[0x5AFB] = static_cast<std::uint8_t>(next);
    return QueueResult::queued;
}

void initialize_sound_queue(CartridgeRam& ram) noexcept {
    auto& b = ram.bytes;
    b[0x5AF8] = b[0x5AF9] = b[0x5AFA] = b[0x5AFB] = 0;
    b[0x5AFC] = 0xFF;
    b[0x5AFD] = b[0x5AFE] = b[0x5AFF] = 0;
    enqueue_sound(ram, 0x03);
    const bool coin = (b[0xF002] & 0x80) != 0;
    b[0xF002] &= 0x7F;
    if (coin) enqueue_sound(ram, 0x0F);
}

SoundRequestResult request_sound(CartridgeRam& ram, std::uint16_t request,
                                 std::uint8_t bios_d00046) noexcept {
    auto& b = ram.bytes;
    const auto high = static_cast<std::uint16_t>(request & 0xFF00);
    if (request >= 0x2000 || static_cast<std::uint8_t>(request) < 0x20 ||
        high == 0x0100 || high == 0x0200 || high == 0x0300) return SoundRequestResult::filtered;
    if (b[0x0088] == 1 &&
        (high == 0 || (b[0xFD82] != 0 && bios_d00046 != 0) || b[0xFD8D] == 0))
        return SoundRequestResult::filtered;
    if (b[0x5AFF] != 0 && request >= 0x1000) return SoundRequestResult::filtered;
    const auto write_index = static_cast<std::uint16_t>((static_cast<std::uint16_t>(b[0x5AFA]) << 8) | b[0x5AFB]);
    if (write_index >= 32) return SoundRequestResult::invalid_index;
    enqueue_sound(ram, static_cast<std::uint8_t>(request >> 8));
    enqueue_sound(ram, static_cast<std::uint8_t>(request));
    return SoundRequestResult::processed;
}

std::uint8_t poll_sound_status(CartridgeRam& ram) noexcept {
    auto& b = ram.bytes;
    const std::uint8_t status = b[0x5AFD];
    if (status == b[0x5AFE]) return 0xFF;
    b[0x5AFE] = status;
    if ((status & 0x80) == 0) return 0xFF;
    return static_cast<std::uint8_t>((status - 0x80) >> 1);
}

bool player_start_entry(CartridgeRam& ram) noexcept {
    auto& b = ram.bytes;
    if (b[0xFDAF] != 1 && b[0xFDAF] != 2) {
        b[0xFDB4] = 0;
        return true;
    }
    std::uint8_t available = 0;
    for (unsigned player = 0; player < 4; ++player) {
        const auto state = b[0xFDB6 + player];
        if (state == 0 || state == 2) available |= static_cast<std::uint8_t>(1U << player);
    }
    std::uint8_t selected = static_cast<std::uint8_t>(b[0xFDB4] & available & b[0xF003] & ~b[0xF004]);
    if (b[0xFD82] == 0) {
        // The 68k SBCD consumes one packed-BCD credit for players 1 and 2.
        // Reject malformed BCD before touching RAM; no claim is made for it.
        for (unsigned player = 0; player < 2; ++player) {
            const auto credit = b[0x0004 + player];
            if ((selected & (1U << player)) && ((credit & 0x0F) > 9 || (credit >> 4) > 9)) return false;
        }
        for (unsigned player = 0; player < 2; ++player) {
            const auto mask = static_cast<std::uint8_t>(1U << player);
            if ((selected & mask) == 0) continue;
            auto& credit = b[0x0004 + player];
            if (credit == 0) {
                selected &= static_cast<std::uint8_t>(~mask);
            } else if ((credit & 0x0F) == 0) {
                credit = static_cast<std::uint8_t>(credit - 0x10 + 9);
            } else {
                --credit;
            }
        }
    }
    b[0xF004] |= selected;
    b[0xFDB4] = selected;
    if (selected != 0) b[0xFDAF] = 2;
    return true;
}

std::uint8_t commit_pending_players(CartridgeRam& ram) noexcept {
    auto& b = ram.bytes;
    const auto pending = b[0xF004];
    for (int player = 3; player >= 0; --player) {
        const auto mask = static_cast<std::uint8_t>(1U << player);
        b[0xF004] &= static_cast<std::uint8_t>(~mask);
        if (pending & mask) b[0xFDB6 + player] = 1;
    }
    b[0x0088] = b[0xFDAF];
    return pending;
}

bool players_active_or_pending(CartridgeRam& ram) noexcept {
    auto& b = ram.bytes;
    if (b[0xFDB6] == 1 || b[0xFDB6] == 2 || b[0xFDB7] == 1 || b[0xFDB7] == 2) return true;
    const auto permitted = b[0xF003];
    b[0xF003] = 0;
    if (b[0xF004] != 0) {
        b[0xF003] = permitted;
        return true;
    }
    return false;
}

void request_players(CartridgeRam& ram, std::uint8_t player_mask) noexcept {
    ram.bytes[0xFDAF] = 2;
    ram.bytes[0xF004] |= player_mask;
}

void initialize_user_flag(CartridgeRam& ram) noexcept {
    ram.bytes[0xFD8B] = 2;
}

void initialize_frame_scheduler(CartridgeRam& ram) noexcept {
    auto& b = ram.bytes;
    b[0x008A] = b[0x008B] = b[0x008C] = b[0x008D] = 0;
    b[0x1092] = 0x00;
    b[0x1093] = 0x10;
    b[0x1094] = 0x10;
    b[0x1095] = 0x92;
}

} // namespace mslug2::recomp
