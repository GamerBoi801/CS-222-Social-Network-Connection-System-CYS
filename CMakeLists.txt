cmake_minimum_required(VERSION 3.16)
project(GIKIConnect CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT MSVC)
    # -Wno-unused-parameter keeps the stub phase quiet; remove it once everything is implemented.
    add_compile_options(-Wall -Wextra -Wno-unused-parameter)
endif()

file(GLOB_RECURSE ALL_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
list(REMOVE_ITEM ALL_SOURCES ${CMAKE_SOURCE_DIR}/src/main.cpp)

# Everything except main.cpp goes into a library that both the app and the tests use
add_library(core STATIC ${ALL_SOURCES})
target_include_directories(core PUBLIC ${CMAKE_SOURCE_DIR}/include)

add_executable(giki_connect src/main.cpp)
target_link_libraries(giki_connect core)

add_executable(test_ds tests/test_ds.cpp)
target_link_libraries(test_ds core)

add_executable(test_graph tests/test_graph.cpp)
target_link_libraries(test_graph core)

enable_testing()
add_test(NAME data_structures COMMAND test_ds)
add_test(NAME graph COMMAND test_graph)
