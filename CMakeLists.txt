cmake_minimum_required(VERSION 3.16)
project(clippackage LANGUAGES CXX)

option(CLIPPACKAGE_BUILD_TOOL "Build the clippack command-line tool" ON)
option(CLIPPACKAGE_BUILD_TESTS "Build and register the tests" ON)

add_library(clippackage STATIC
    src/writer.cpp
    src/files.cpp
    src/miniaudio_impl.cpp)
target_include_directories(clippackage PUBLIC include)
target_compile_features(clippackage PUBLIC cxx_std_17)
if(MSVC)
    target_compile_options(clippackage PRIVATE /utf-8 /W4)
    # The bundled miniaudio header is compiled as is.
    set_source_files_properties(src/miniaudio_impl.cpp PROPERTIES COMPILE_OPTIONS "/W0")
else()
    target_compile_options(clippackage PRIVATE -Wall -Wextra)
    set_source_files_properties(src/miniaudio_impl.cpp PROPERTIES COMPILE_OPTIONS "-w")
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
