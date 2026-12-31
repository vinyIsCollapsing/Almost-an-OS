cmake_minimum_required(VERSION 3.16)
project(almost-os LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_executable(almost-os
    main.cpp
    src/hw/CPU.cpp
    src/os/ProcessManager.cpp
    src/os/Scheduler.cpp
    src/os/Shell.cpp
)

target_include_directories(almost-os PRIVATE src)
target_compile_options(almost-os PRIVATE
    -Wall -Wextra -Wpedantic
)

find_package(Threads REQUIRED)
target_link_libraries(almost-os PRIVATE Threads::Threads)