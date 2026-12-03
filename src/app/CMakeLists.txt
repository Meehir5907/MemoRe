find_package(Qt6 REQUIRED COMPONENTS Quick QuickControls2)

qt_standard_project_setup(REQUIRES 6.5)

qt_add_executable(memore
    main.cpp
)

qt_add_qml_module(memore
    URI MemoRe
    VERSION 1.0
    SOURCES
        session_controller.hpp
        session_controller.cpp
    QML_FILES
        Main.qml
)

target_include_directories(memore PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(memore PRIVATE
    memore_core
    Qt6::Quick
    Qt6::QuickControls2
)

if(MSVC)
    target_compile_options(memore PRIVATE /W4)
else()
    target_compile_options(memore PRIVATE -Wall -Wextra)
endif()
