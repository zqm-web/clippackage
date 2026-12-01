cmake_minimum_required(VERSION 3.16)
project(clippackage LANGUAGES C CXX)

option(CLIPPACKAGE_BUILD_TOOL "Build the clippack command-line tool" ON)
option(CLIPPACKAGE_BUILD_TESTS "Build and register the tests" ON)

# Ogg Vorbis encoder for the mix preview (BSD-3-Clause, see
# thirdparty/libogg/COPYING and thirdparty/libvorbis/COPYING).
set(CLIPPACKAGE_VORBIS_SOURCES
    thirdparty/libogg/src/bitwise.c
    thirdparty/libogg/src/framing.c
    thirdparty/libvorbis/lib/analysis.c
    thirdparty/libvorbis/lib/bitrate.c
    thirdparty/libvorbis/lib/block.c
    thirdparty/libvorbis/lib/codebook.c
    thirdparty/libvorbis/lib/envelope.c
    thirdparty/libvorbis/lib/floor0.c
    thirdparty/libvorbis/lib/floor1.c
    thirdparty/libvorbis/lib/info.c
    thirdparty/libvorbis/lib/lookup.c
    thirdparty/libvorbis/lib/lpc.c
    thirdparty/libvorbis/lib/lsp.c
    thirdparty/libvorbis/lib/mapping0.c
    thirdparty/libvorbis/lib/mdct.c
    thirdparty/libvorbis/lib/psy.c
    thirdparty/libvorbis/lib/registry.c
    thirdparty/libvorbis/lib/res0.c
    thirdparty/libvorbis/lib/sharedbook.c
    thirdparty/libvorbis/lib/smallft.c
    thirdparty/libvorbis/lib/synthesis.c
    thirdparty/libvorbis/lib/vorbisenc.c
    thirdparty/libvorbis/lib/window.c
)

add_library(clippackage STATIC
    src/writer.cpp
    src/files.cpp
    src/vorbis_preview.cpp
    src/miniaudio_impl.cpp
    ${CLIPPACKAGE_VORBIS_SOURCES})
target_include_directories(clippackage PUBLIC include
    PRIVATE thirdparty/libogg/include thirdparty/libvorbis/include thirdparty/libvorbis/lib)
target_compile_features(clippackage PUBLIC cxx_std_17)
if(MSVC)
    target_compile_options(clippackage PRIVATE /utf-8 /W4)
    # Bundled third-party sources are compiled as they are.
    set_source_files_properties(src/miniaudio_impl.cpp ${CLIPPACKAGE_VORBIS_SOURCES}
        PROPERTIES COMPILE_OPTIONS "/W0" COMPILE_DEFINITIONS "_CRT_SECURE_NO_WARNINGS")
else()
    target_compile_options(clippackage PRIVATE -Wall -Wextra)
    set_source_files_properties(src/miniaudio_impl.cpp ${CLIPPACKAGE_VORBIS_SOURCES}
        PROPERTIES COMPILE_OPTIONS "-w")
    find_package(Threads REQUIRED)
    target_link_libraries(clippackage PUBLIC Threads::Threads ${CMAKE_DL_LIBS})
    if(UNIX AND NOT APPLE)
        target_link_libraries(clippackage PUBLIC m)
    endif()
endif()

if(CLIPPACKAGE_BUILD_TOOL)
    add_executable(clippack tools/clippack.cpp)
    target_link_libraries(clippack PRIVATE clippackage)
    if(MSVC)
        target_compile_options(clippack PRIVATE /utf-8 /W4)
    endif()
endif()

if(CLIPPACKAGE_BUILD_TESTS AND CLIPPACKAGE_BUILD_TOOL)
    enable_testing()
    find_package(Python3 COMPONENTS Interpreter)
    if(Python3_Interpreter_FOUND)
        add_test(NAME clippack COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_clippack.py" "$<TARGET_FILE:clippack>")
    endif()
endif()
