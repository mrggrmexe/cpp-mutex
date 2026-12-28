#include "mutex.hpp"

#include <catch2/catch_test_macros.hpp>

#include <barrier>
#include <chrono>
#include <latch>
#include <thread>

TEST_CASE("Пробуждение всех ожидающих по цепочке", "[mutex][notify]") {
  stdlike::Mutex mutex;
  constexpr int count = 4;
  std::latch ready(count);
  std::thread threads[count];
  int completed = 0;

  mutex.Lock();
  for (auto& thread : threads) {
    thread = std::thread([&] {
      ready.count_down();
      mutex.Lock();
      ++completed;
      mutex.Unlock();
    });
  }
  ready.wait();
  std::this_thread::sleep_for(std::chrono::milliseconds(20));
  mutex.Unlock();

  for (auto& thread : threads) {
    thread.join();
  }
  CHECK(completed == count);
}

TEST_CASE("Освобождение при входе в ожидание", "[mutex][notify]") {
  stdlike::Mutex mutex;
  std::barrier sync(2);
  constexpr int rounds = 1000;
  int completed = 0;

  std::thread waiter([&] {
    for (int i = 0; i < rounds; ++i) {
      sync.arrive_and_wait();
      mutex.Lock();
      ++completed;
      mutex.Unlock();
      sync.arrive_and_wait();
    }
  });

  for (int i = 0; i < rounds; ++i) {
    mutex.Lock();
    sync.arrive_and_wait();
    mutex.Unlock();
    sync.arrive_and_wait();
  }
  waiter.join();
  CHECK(completed == rounds);
}
