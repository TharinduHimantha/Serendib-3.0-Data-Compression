cmake_minimum_required(VERSION 3.20)
project(FloatPackerLib LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

# Embedded flags (No exceptions/RTTI)
add_compile_options(-Wall -Wextra -fno-exceptions -fno-rtti)

add_library(FloatPacker STATIC src/FloatPacker.cpp)
target_include_directories(FloatPacker PUBLIC include)

add_executable(packer_test main.cpp)
target_link_libraries(packer_test PRIVATE FloatPacker)