# Simulation and tests, for a computer. The robot itself is built from
# firmware/DrawBot/DrawBot.ino with the Arduino IDE.
cmake_minimum_required(VERSION 3.13)
project(DrawBot CXX)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()
if(MSVC)
  add_compile_definitions(_USE_MATH_DEFINES)
else()
  add_compile_options(-Wall -Wextra)
endif()
file(GLOB CORE firmware/DrawBot/src/core/*.cpp)
add_library(core STATIC ${CORE} sim/World.cpp)
add_executable(drawbot_sim sim/main.cpp)
target_link_libraries(drawbot_sim core)
add_executable(drawbot_tests tests/test_robot.cpp)
target_link_libraries(drawbot_tests core)
enable_testing()
add_test(NAME robot COMMAND drawbot_tests)

# Type-checks the ESP32 files against stand-in declarations. It catches typos,
# but only the Arduino IDE can really build them.
if(NOT MSVC)
  add_test(NAME esp32_typecheck COMMAND ${CMAKE_CXX_COMPILER} -std=c++14 -fsyntax-only -Wall -Wextra
    -I${CMAKE_SOURCE_DIR}/tests/arduino_stubs -x c++ ${CMAKE_SOURCE_DIR}/firmware/DrawBot/DrawBot.ino)
endif()
