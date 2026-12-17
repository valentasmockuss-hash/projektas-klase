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