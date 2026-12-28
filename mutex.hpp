#pragma once

namespace stdlike {

class Mutex {
 public:
  void Lock();    // Захват
  void Unlock();  // Освобождение
};

}
