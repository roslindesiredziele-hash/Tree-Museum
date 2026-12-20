cmake_minimum_required(VERSION 3.20)

project(TreeMuseum LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(tree_structures
    src/BST.cpp
    src/AVL.cpp
    src/TernaryTree.cpp
    Utils/Utils.cpp
)

target_include_directories(tree_structures PUBLIC src Utils)

add_executable(tree_benchmark
    src/main.cpp
    src/Benchmark.cpp
)
target_link_libraries(tree_benchmark PRIVATE tree_structures)

include(CTest)
if(BUILD_TESTING)
    add_executable(tree_tests tests/tree_tests.cpp)
    target_link_libraries(tree_tests PRIVATE tree_structures)
    add_test(NAME tree_tests COMMAND tree_tests)
endif()
