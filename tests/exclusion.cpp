#include "mutex.hpp"

#include <catch2/catch_test_macros.hpp>

#include <atomic>
#include <barrier>
#include <thread>

TEST_CASE("Взаимное исключение", "[mutex][exclusion]") {
  stdlike::Mutex mutex;
  std::barrier start(2);
  std::atomic<int> active{0};
  std::atomic<bool> overlap{false};

  auto run = [&] {
    start.arrive_and_wait();
    for (int i = 0; i < 1000; ++i) {
      mutex.Lock();
      if (active.fetch_add(1, std::memory_order_relaxed) != 0) {
        overlap.store(true, std::memory_order_relaxed);
      }
      std::this_thread::yield();
      active.fetch_sub(1, std::memory_order_relaxed);
      mutex.Unlock();
    }
  };

  std::thread worker(run);
  run();
  worker.join();
  CHECK_FALSE(overlap.load());
}

TEST_CASE("Видимость данных после смены владельца", "[mutex][exclusion]") {
  stdlike::Mutex mutex;
  int value = 0;
  int observed = 0;

  mutex.Lock();
  std::thread reader([&] {
    mutex.Lock();
    observed = value;
    mutex.Unlock();
  });
  value = 42;
  mutex.Unlock();

  reader.join();
  CHECK(observed == 42);
}
