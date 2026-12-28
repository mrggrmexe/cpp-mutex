#include "mutex.hpp"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <ctime>
#include <latch>
#include <thread>

using namespace std::chrono;

TEST_CASE("Блокировка без активного ожидания", "[mutex][blocking]") {
  stdlike::Mutex mutex;
  std::latch ready(1);
  constexpr auto hold = 200ms;
  steady_clock::duration elapsed{};
  timespec before{}, after{};
  bool measured = false;

  mutex.Lock();
  std::thread waiter([&] {
    measured = clock_gettime(CLOCK_THREAD_CPUTIME_ID, &before) == 0;
    const auto start = steady_clock::now();
    ready.count_down();
    mutex.Lock();
    elapsed = steady_clock::now() - start;
    measured = measured && clock_gettime(CLOCK_THREAD_CPUTIME_ID, &after) == 0;
    mutex.Unlock();
  });

  ready.wait();
  std::this_thread::sleep_for(hold);
  mutex.Unlock();
  waiter.join();

  REQUIRE(measured);
  const auto cpu = seconds(after.tv_sec - before.tv_sec) +
                   nanoseconds(after.tv_nsec - before.tv_nsec);
  CHECK(elapsed >= hold);
  CHECK(cpu < hold / 4);
}
