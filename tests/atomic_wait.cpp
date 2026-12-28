#include <catch2/catch_test_macros.hpp>

#include <atomic>
#include <cstdint>

TEST_CASE("atomic::wait возвращается при несовпадении значений") {
    std::atomic<std::uint32_t> state{0};
    state.wait(1);
    CHECK(state.load() == 0);
}
