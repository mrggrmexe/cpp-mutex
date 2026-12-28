#include "mutex.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE("Захват и освобождение", "[mutex]") {
  stdlike::Mutex mutex;
  mutex.Lock();
  mutex.Unlock();
  SUCCEED();
}

TEST_CASE("Повторный захват", "[mutex]") {
  stdlike::Mutex mutex;
  mutex.Lock();
  mutex.Unlock();
  mutex.Lock();
  mutex.Unlock();
  SUCCEED();
}

TEST_CASE("Независимость экземпляров", "[mutex]") {
  stdlike::Mutex first, second;
  first.Lock();
  second.Lock();
  second.Unlock();
  first.Unlock();
  SUCCEED();
}
