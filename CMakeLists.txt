cmake_minimum_required(VERSION 3.25)
project(EulerFluidSolver LANGUAGES CXX)

# --- Settings for the whole project
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(MSVC)
  add_compile_options(/W4 /permissive- /utf-8)
else()
  add_compile_options(-Wall -Wextra)
endif()

# --- 1. The solver library: all the real code.
#     New .cpp file in src/ ? Add it to this list.
add_library(euler_core STATIC
  src/flow_case.cpp
)
target_include_directories(euler_core PUBLIC src)

# --- 2. The program: a thin main() that calls the library.
add_executable(euler app/main.cpp)
target_link_libraries(euler PRIVATE euler_core)

# --- 3. The tests: one small program per file tests/<name>.cpp
#     New test ? Add a line add_euler_test(<name>).
enable_testing()
function(add_euler_test name)
  add_executable(${name} tests/${name}.cpp)
  target_link_libraries(${name} PRIVATE euler_core)
  add_test(NAME ${name} COMMAND ${name})
endfunction()

add_euler_test(test_flow_case)
