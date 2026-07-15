cmake_minimum_required(VERSION 3.10)
project(PongGame C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Find SDL2
find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS})

# Create executable
add_executable(pong pong.c)

# Link SDL2
target_link_libraries(pong ${SDL2_LIBRARIES} m)

# Compiler flags
if(MSVC)
    target_compile_options(pong PRIVATE /W4)
else()
    target_compile_options(pong PRIVATE -Wall -Wextra -Wpedantic)
endif()
