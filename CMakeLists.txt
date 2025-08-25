
cmake_minimum_required(VERSION 3.12)
project(todo_app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(todo_lib
    src/TodoList.cpp
    src/FileStorage.cpp
)

target_include_directories(todo_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(todo
    src/main.cpp
)
target_link_libraries(todo PRIVATE todo_lib)

enable_testing()

add_executable(unit_tests
    tests/mini_test.hpp
    tests/test_todo.cpp
)
target_link_libraries(unit_tests PRIVATE todo_lib)
add_test(NAME unit COMMAND unit_tests)
