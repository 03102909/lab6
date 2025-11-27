cmake_minimum_required(VERSION 3.20)
project(lab6 CXX)

set(CMAKE_CXX_COMPILER "/opt/homebrew/bin/g++-15")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_EXTENSIONS False)

set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

execute_process(
        COMMAND xcrun --show-sdk-path
        OUTPUT_VARIABLE APPLE_SDK_PATH
        OUTPUT_STRIP_TRAILING_WHITESPACE
)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --sysroot=${APPLE_SDK_PATH}")

add_compile_options(-fdiagnostics-color=always)

add_executable(lab6 main.cpp
        StreamProcessor.h
        StreamProcessor.cpp
)

find_package(TBB REQUIRED)
find_package(Threads REQUIRED)

target_link_libraries(lab6 PRIVATE
        Threads::Threads
        TBB::tbb
)