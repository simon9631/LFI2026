cmake_minimum_required(VERSION 3.16)

project(oop-assignments)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-c++98-compat -Wno-c++98-compat-pedantic -Wno-self-assign-overloaded -Wno-missing-braces -Wno-self-move")
  set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDLL")
else()
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address -Wall -Wextra -pedantic -Werror -Wno-self-assign-overloaded -Wno-missing-braces -Wno-self-move")
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(.)

add_subdirectory(sum)
add_subdirectory(gcd)
add_subdirectory(rational)
add_subdirectory(array)
add_subdirectory(matrix)
add_subdirectory(string)