#pragma once

// A few threads that draw one picture together. They sleep in between.

#include <algorithm>
#include <atomic>
#include <functional>
#include <thread>
#include <vector>

namespace mslug2::platform {

class Workers {
public:
    // Together with the calling thread, at most `most` of them.
    explicit Workers(unsigned most) {
        const unsigned threads = std::clamp(std::thread::hardware_concurrency() / 2U, 1U, most);
        for (unsigned i = 1U; i < threads; ++i) threads_.emplace_back([this] { work(); });
    }
    ~Workers() {
        quit_ = true;
        ++job_;
        job_.notify_all();
        for (auto& thread : threads_) thread.join();
    }
    Workers(const Workers&) = delete;
    Workers& operator=(const Workers&) = delete;

    // Calls part(0) .. part(parts - 1), each once, and returns when all have ended.
    void run(int parts, const std::function<void(int)>& part) {
        part_ = &part;
        parts_ = parts;
        next_ = 0;
        busy_ = static_cast<unsigned>(threads_.size());
        ++job_;
        job_.notify_all();
        take_parts();
        for (auto left = busy_.load(); left != 0U; left = busy_.load()) busy_.wait(left);
    }

private:
    void take_parts() {
        for (int index = next_++; index < parts_; index = next_++) (*part_)(index);
    }
    void work() {
        for (unsigned seen = 0U;;) {
            job_.wait(seen);
            seen = job_;
            if (quit_) return;
            take_parts();
            if (--busy_ == 0U) busy_.notify_one();
        }
    }

    std::vector<std::thread> threads_{};
    const std::function<void(int)>* part_ = nullptr;
    int parts_ = 0;
    std::atomic<int> next_{0};
    std::atomic<unsigned> busy_{0U}, job_{0U};
    std::atomic<bool> quit_{false};
};

}  // namespace mslug2::platform
