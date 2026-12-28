#include "mutex.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <barrier>
#include <thread>
#include <vector>

TEST_CASE("Счётчик под нагрузкой", "[mutex][stress]") {
  const int count = GENERATE(2, 8, 16);
  constexpr int iterations = 25000;
  stdlike::Mutex mutex;
  std::barrier start(count);
  std::vector<std::thread> threads;
  int counter = 0;

  for (int i = 0; i < count; ++i) {
    threads.emplace_back([&] {
      start.arrive_and_wait();  // Старт
      for (int j = 0; j < iterations; ++j) {
        mutex.Lock();
        ++counter;
        mutex.Unlock();
      }
    });
  }

  for (auto& thread : threads) {
    thread.join();
  }
  CHECK(counter == count * iterations);
}
