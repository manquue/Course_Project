cmake_minimum_required(VERSION 3.16)

project(text_editor_tests LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Test)

enable_testing()

add_executable(text_editor_test
    tests_src/main.cpp
    tests_src/tests.cpp
    tests_src/tests.hpp
    ../src/filemanager.cpp
    ../src/mainwindow.cpp
)

target_include_directories(text_editor_test PRIVATE ../src)
target_link_libraries(text_editor_test PRIVATE Qt6::Core Qt6::Widgets Qt6::Test)

add_test(NAME text_editor_test COMMAND text_editor_test)
