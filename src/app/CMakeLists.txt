find_package(Qt6 REQUIRED COMPONENTS Quick QuickControls2 Multimedia)

qt_standard_project_setup(REQUIRES 6.5)

qt_add_executable(memore
    main.cpp
)

qt_add_qml_module(memore
    URI MemoRe
    VERSION 1.0
    SOURCES
        audio_engine.hpp
        audio_engine.cpp
        session_controller.hpp
        session_controller.cpp
    QML_FILES
        Main.qml
)

qt_add_resources(memore "audio_assets"
    PREFIX "/audio"
    BASE "${CMAKE_SOURCE_DIR}/assets/audio"
    FILES
        "${CMAKE_SOURCE_DIR}/assets/audio/c.wav"
        "${CMAKE_SOURCE_DIR}/assets/audio/h.wav"
        "${CMAKE_SOURCE_DIR}/assets/audio/k.wav"
        "${CMAKE_SOURCE_DIR}/assets/audio/l.wav"
        "${CMAKE_SOURCE_DIR}/assets/audio/q.wav"
        "${CMAKE_SOURCE_DIR}/assets/audio/r.wav"
        "${CMAKE_SOURCE_DIR}/assets/audio/s.wav"
        "${CMAKE_SOURCE_DIR}/assets/audio/t.wav"
)

target_include_directories(memore PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(memore PRIVATE
    memore_core
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Multimedia
)

if(MSVC)
    target_compile_options(memore PRIVATE /W4)
else()
    target_compile_options(memore PRIVATE -Wall -Wextra)
endif()
