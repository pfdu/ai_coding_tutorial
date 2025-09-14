cmake_minimum_required(VERSION 3.14)
project(ai_coding_tutorial)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置编译选项
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

# 包含目录
include_directories(include)

# 查找Google Test
find_package(GTest QUIET)
if(NOT GTest_FOUND)
    # 如果没有找到系统安装的GTest，使用FetchContent下载
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9fd7188ec8e5902e4ec0908.zip
    )
    # For Windows: Prevent overriding the parent project's compiler/linker settings
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

# 创建库
add_library(bitwidth_converter
    src/bitwidth_converter.cpp
)

target_include_directories(bitwidth_converter PUBLIC include)

# 创建可执行文件用于演示
add_executable(demo
    examples/demo.cpp
)

target_link_libraries(demo bitwidth_converter)

# 创建测试可执行文件
if(GTest_FOUND OR TARGET gtest_main)
    add_executable(test_bitwidth_converter
        tests/test_bitwidth_converter.cpp
    )
    
    if(GTest_FOUND)
        target_link_libraries(test_bitwidth_converter 
            bitwidth_converter 
            GTest::gtest_main
        )
    else()
        target_link_libraries(test_bitwidth_converter 
            bitwidth_converter 
            gtest_main
        )
    endif()
    
    # 启用测试
    enable_testing()
    add_test(NAME BitwidthConverterTests COMMAND test_bitwidth_converter)
endif()

# 安装规则
install(TARGETS bitwidth_converter
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

install(DIRECTORY include/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
)