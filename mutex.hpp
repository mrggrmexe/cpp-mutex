#pragma once

#include <atomic>
#include <cstdint>

namespace stdlike {

class Mutex {
 public:
  void Lock();    // Захват
  void Unlock();  // Освобождение

 private:
  enum State : std::uint32_t {
    kUnlocked = 0,   // Свободен
    kLocked = 1,     // Занят
    kContended = 2,  // Конкуренция
  };

  std::atomic<std::uint32_t> state_{kUnlocked};
};

}
