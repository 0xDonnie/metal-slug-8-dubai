#pragma once

#include "mslug2/recomp/cartridge.h"

#include <memory>

namespace mslug2::recomp::detail {

inline CartridgeRam*& active_ram_tx_slot() noexcept {
    thread_local CartridgeRam* slot = nullptr;
    return slot;
}

inline bool is_active_ram_transaction(const CartridgeRam& ram) noexcept {
    return active_ram_tx_slot() == &ram;
}

class ActiveRamTxGuard {
public:
    explicit ActiveRamTxGuard(CartridgeRam& ram) noexcept
        : prev_(active_ram_tx_slot()) {
        active_ram_tx_slot() = &ram;
    }
    ~ActiveRamTxGuard() noexcept {
        active_ram_tx_slot() = prev_;
    }
    ActiveRamTxGuard(const ActiveRamTxGuard&) = delete;
    ActiveRamTxGuard& operator=(const ActiveRamTxGuard&) = delete;

private:
    CartridgeRam* prev_;
};

class ScopedRamTransaction {
public:
    explicit ScopedRamTransaction(CartridgeRam& target)
        : target_(target),
          prev_(active_ram_tx_slot()),
          owns_(active_ram_tx_slot() != &target),
          work_(owns_ ? std::make_unique<CartridgeRam>(target) : nullptr) {
        active_ram_tx_slot() = owns_ ? work_.get() : &target;
    }
    ~ScopedRamTransaction() noexcept {
        active_ram_tx_slot() = prev_;
    }
    ScopedRamTransaction(const ScopedRamTransaction&) = delete;
    ScopedRamTransaction& operator=(const ScopedRamTransaction&) = delete;

    CartridgeRam& ram() noexcept { return owns_ ? *work_ : target_; }
    void commit() noexcept {
        if (owns_ && !committed_) {
            target_ = *work_;
            committed_ = true;
        }
    }

private:
    CartridgeRam& target_;
    CartridgeRam* prev_;
    bool owns_;
    bool committed_ = false;
    std::unique_ptr<CartridgeRam> work_;
};

}  // namespace mslug2::recomp::detail
