cmake_minimum_required(VERSION 3.15)
project(kvstore VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 编译选项
add_compile_options(-Wall -Wextra -Werror -O2 -g)

# 包含目录
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/third_party/googletest/googletest/include)

# 主库
add_library(kvstore_core
    src/core/db_impl.cc
    src/core/memtable.cc
    src/core/skiplist.cc
    src/core/sstable.cc
    src/util/coding.cc
    src/util/crc32c.cc
    src/util/hash.cc
    src/util/arena.cc
    src/util/env.cc
)

# 测试可执行文件
add_executable(kvstore_test
    test/unit/test_memtable.cc
    test/unit/test_skiplist.cc
    test/unit/test_db.cc
    src/main.cc
)

target_link_libraries(kvstore_test kvstore_core)

# 获取Google Test
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.13.0.tar.gz
)
FetchContent_MakeAvailable(googletest)

# 链接Google Test
target_link_libraries(kvstore_test gtest gtest_main)
