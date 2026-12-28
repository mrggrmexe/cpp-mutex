cmake_minimum_required(VERSION 3.20)
project(cpp_mutex LANGUAGES CXX)

add_library(mutex INTERFACE)
target_compile_features(mutex INTERFACE cxx_std_20)
target_include_directories(mutex INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

include(CTest)
if(BUILD_TESTING)
    find_package(Catch2 3 REQUIRED)
    find_package(Threads REQUIRED)

    add_executable(mutex_tests
        tests/atomic_wait.cpp
        tests/basic.cpp
        tests/notification.cpp
        tests/exclusion.cpp
        tests/blocking.cpp
        tests/stress.cpp
    )
    target_link_libraries(mutex_tests PRIVATE mutex Catch2::Catch2WithMain Threads::Threads)

    include(Catch)
    catch_discover_tests(mutex_tests PROPERTIES TIMEOUT 5)
endif()
