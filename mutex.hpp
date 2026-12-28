#pragma once

#include <atomic>
#include <cstdint>

namespace stdlike {

class Mutex {
 public:
  void Lock() {
    std::uint32_t expected = kUnlocked;
    while (!state_.compare_exchange_weak(expected, kLocked,
                                        std::memory_order_acquire,
                                        std::memory_order_relaxed)) {
      expected = kUnlocked;
    }
  }

  void Unlock() {
    state_.store(kUnlocked, std::memory_order_release);
  }

 private:
  enum State : std::uint32_t {
    kUnlocked = 0,   // Свободен
    kLocked = 1,     // Занят
    kContended = 2,  // Конкуренция
  };

  std::atomic<std::uint32_t> state_{kUnlocked};
};

}
