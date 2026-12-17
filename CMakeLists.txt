cmake_minimum_required(VERSION 3.16)
project(Studentai LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(studentai
    v0.1_projektas.cpp
    funkcijos.cpp
    funkcijos.h
    studentas.h
    zmogus.h
    studentas.cpp
)
if(MSVC)
    target_compile_options(studentai PRIVATE /W4 /utf-8)
else()
    target_compile_options(studentai PRIVATE -O2 -Wall -Wextra -Wpedantic)
endif()

install(TARGETS studentai RUNTIME DESTINATION bin)

add_executable(studentas_demo
    demonstracija.cpp
    studentas.cpp
)

target_compile_definitions(studentas_demo PRIVATE STUDENTAS_DEMO)

install(TARGETS studentas_demo RUNTIME DESTINATION bin)
add_executable(paveldejimo_demo
    paveldejimo_demo.cpp
    studentas.cpp
)
target_compile_definitions(paveldejimo_demo PRIVATE STUDENTAS_DEMO)

install(TARGETS paveldejimo_demo RUNTIME DESTINATION bin)

include(CTest)

if(BUILD_TESTING)
    add_test(NAME studento_kopijavimas COMMAND studentas_demo)
    add_test(NAME studento_paveldejimas COMMAND paveldejimo_demo)
endif()

if(BUILD_TESTING)
    set(DOCTEST_DIR "${CMAKE_CURRENT_BINARY_DIR}/doctest-2.4.11")
    if(NOT EXISTS "${DOCTEST_DIR}/doctest/doctest.h")
        find_package(Git REQUIRED)
        execute_process(
            COMMAND "${GIT_EXECUTABLE}" clone --depth 1 --branch v2.4.11
                https://github.com/doctest/doctest.git "${DOCTEST_DIR}"
            RESULT_VARIABLE doctest_busena
        )
        if(NOT doctest_busena STREQUAL "0")
            message(FATAL_ERROR "Nepavyko atsisiusti doctest.")
        endif()
    endif()

    add_executable(studentu_testai testai.cpp studentas.cpp)
    target_include_directories(studentu_testai SYSTEM PRIVATE "${DOCTEST_DIR}")
    add_test(NAME studentu_unit_testai COMMAND studentu_testai)
endif()