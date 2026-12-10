cmake_minimum_required(VERSION 3.10)
project(Lab5_DynamicLibraries VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(impl1 SHARED gcf_euclid.cpp pi_leibniz.cpp)
target_include_directories(impl1 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
set_target_properties(impl1 PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

add_library(impl2 SHARED gcf_naive.cpp pi_wallis.cpp)
target_include_directories(impl2 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
set_target_properties(impl2 PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

add_executable(program1 program1.cpp)
target_link_libraries(program1 PRIVATE impl1)
target_include_directories(program1 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
set_target_properties(program1 PROPERTIES
    BUILD_RPATH "${CMAKE_BINARY_DIR}"
)

add_executable(program2 program2.cpp)
target_link_libraries(program2 PRIVATE dl)
target_include_directories(program2 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})