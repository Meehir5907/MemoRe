find_package(Qt6 REQUIRED COMPONENTS Quick QuickControls2 Multimedia)

qt_standard_project_setup(REQUIRES 6.5)

qt_add_library(memore_app STATIC)

qt_add_qml_module(memore_app
    URI MemoRe
    VERSION 1.0
    OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/MemoRe"
    SOURCES
        audio_engine.hpp
        audio_engine.cpp
        session_controller.hpp
        session_controller.cpp
    QML_FILES
        Main.qml
)

qt_add_resources(memore_app "audio_assets"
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

target_include_directories(memore_app PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(memore_app PUBLIC
    memore_core
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Multimedia
)

qt_add_executable(memore
    main.cpp
)

target_link_libraries(memore PRIVATE
    memore_app
    memore_appplugin
)

if(MSVC)
    target_compile_options(memore_app PRIVATE /W4)
    target_compile_options(memore PRIVATE /W4)
else()
    target_compile_options(memore_app PRIVATE -Wall -Wextra)
    target_compile_options(memore PRIVATE -Wall -Wextra)
endif()
