cmake_minimum_required(VERSION 3.30)
project(MemoRe VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

option(MEMORE_BUILD_TESTS "Build core unit tests" ON)
option(MEMORE_ENABLE_SANITIZERS "Enable ASan and UBSan" OFF)
option(MEMORE_BUILD_APP "Build Qt/QML application" ON)

add_library(memore_core STATIC
    src/core/types.hpp
    src/core/types.cpp
    src/core/generator.hpp
    src/core/generator.cpp
    src/core/session.hpp
    src/core/session.cpp
    src/core/storage.hpp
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

if(MEMORE_BUILD_APP)
    add_subdirectory(src/app)
endif()

if(MEMORE_BUILD_TESTS)
    enable_testing()

    function(add_cat_test cat name)
        set(target "test_${cat}_${name}")
        add_executable(${target} "tests/test_${name}.cpp")
        target_include_directories(${target} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests")
        target_link_libraries(${target} PRIVATE memore_core ${ARGN})
        if(MSVC)
            target_compile_options(${target} PRIVATE /W4)
        else()
            target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
        endif()
        add_test(NAME "${cat}.${name}" COMMAND ${target})
    endfunction()

    add_cat_test(core types)
    add_cat_test(core generator)
    add_cat_test(core session)
    add_cat_test(core storage)

    if(MEMORE_BUILD_APP)
        find_package(Qt6 REQUIRED COMPONENTS Test)
        add_cat_test(app controller memore_app Qt6::Test)
        set_tests_properties(app.controller PROPERTIES
            ENVIRONMENT "QT_QPA_PLATFORM=offscreen;ASAN_OPTIONS=detect_leaks=0"
        )
    endif()
endif()
