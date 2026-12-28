#pragma once

#include <atomic>
#include <cstdint>

namespace stdlike {

class Mutex {
 public:
  void Lock() {
    std::uint32_t expected = kUnlocked;
    if (state_.compare_exchange_strong(expected, kLocked,
                                       std::memory_order_acquire,
                                       std::memory_order_relaxed)) {
      return;
    }

    while (state_.exchange(kContended, std::memory_order_acquire) != kUnlocked) {
      state_.wait(kContended, std::memory_order_relaxed);  // Ожидание
    }
  }

  void Unlock() {
    if (state_.exchange(kUnlocked, std::memory_order_release) == kContended) {
      state_.notify_one();  // Пробуждение
    }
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
