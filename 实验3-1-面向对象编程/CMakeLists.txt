cmake_minimum_required(VERSION 3.16)

project(adas_lab31 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(adas_lab31 STATIC
    src/Command.cpp
    src/Executor.cpp
    src/ExecutorImpl.cpp
    src/PoseHandler.cpp)

target_include_directories(adas_lab31 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

include(CTest)

if(BUILD_TESTING)
    # GoogleTest：优先使用课程起始工程提供的版本（三选一），其次使用系统安装的 GTest。
    #   1) -DADAS_GTEST_SOURCE=<googletest 源码目录>
    #   2) 把 googletest 放到本目录 third_party/googletest
    #   3) find_package(GTest)
    if(NOT TARGET GTest::gtest_main)
        if(DEFINED ADAS_GTEST_SOURCE)
            add_subdirectory(${ADAS_GTEST_SOURCE} ${CMAKE_BINARY_DIR}/googletest EXCLUDE_FROM_ALL)
        elseif(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/third_party/googletest/CMakeLists.txt)
            add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/third_party/googletest
                             ${CMAKE_BINARY_DIR}/googletest EXCLUDE_FROM_ALL)
        else()
            find_package(GTest CONFIG QUIET)
        endif()
    endif()

    if(NOT TARGET GTest::gtest_main)
        message(FATAL_ERROR
            "未找到 GoogleTest：请用 -DADAS_GTEST_SOURCE=<googletest 目录> 指定课程提供的版本，"
            "或安装 GTest 后重新配置。")
    endif()

    add_executable(adas_lab31_test
        tests/ExecutorTest.cpp
    tests/ExecutorRefactorTest.cpp)
    target_link_libraries(adas_lab31_test PRIVATE adas_lab31 GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(adas_lab31_test)
endif()
