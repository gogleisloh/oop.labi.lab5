cmake_minimum_required(VERSION 3.15)
project(Lab05_Stack_MemoryResource)

set(CMAKE_CXX_STANDARD 20)

add_executable(lab05
    main.cpp
    fixed_block_memory_resource.cpp
)

enable_testing()
find_package(GTest REQUIRED)
add_executable(tests
    test.cpp
    fixed_block_memory_resource.cpp
)
target_link_libraries(tests GTest::gtest GTest::gtest_main)
add_test(NAME RunTests COMMAND tests)