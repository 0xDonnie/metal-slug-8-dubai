#pragma once

// HAL: a connection to one other machine, as UDP gives it. Packets may get lost, come twice or in another order.

#include <cstddef>
#include <cstdint>
#include <span>

namespace mslug2::hal {

class Datagrams {
public:
    static constexpr std::size_t kLargest = 512U;       // bytes in a packet; no network splits these

    virtual ~Datagrams() = default;
    // To the other machine. Before accept(), to whoever sent the last packet that receive() returned.
    virtual void send(std::span<const std::uint8_t> packet) = 0;
    // The next packet that has arrived and its length; 0: none. Never waits.
    virtual std::size_t receive(std::span<std::uint8_t, kLargest> packet) = 0;
    // The sender of the last packet is the other machine; nobody else is listened to any more.
    virtual void accept() = 0;
};

}  // namespace mslug2::hal
