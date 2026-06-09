cmake_minimum_required(VERSION 3.30)
project(MemoRe VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)

option(MEMORE_BUILD_TESTS "Build core unit tests" ON)
option(MEMORE_ENABLE_SANITIZERS "Enable ASan and UBSan" OFF)

add_library(memore_core STATIC
    src/core/types.hpp
    src/core/types.cpp
)

target_compile_features(memore_core PUBLIC cxx_std_26)
target_include_directories(memore_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

if(MSVC)
    target_compile_options(memore_core PRIVATE /W4)
else()
    target_compile_options(memore_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(MEMORE_ENABLE_SANITIZERS AND NOT MSVC)
    target_compile_options(memore_core PUBLIC -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(memore_core PUBLIC -fsanitize=address,undefined)
endif()

if(MEMORE_BUILD_TESTS)
    enable_testing()

    add_executable(test_types tests/test_types.cpp)
    target_link_libraries(test_types PRIVATE memore_core)
    add_test(NAME core.types COMMAND test_types)
endif()
