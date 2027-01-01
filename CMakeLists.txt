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

# Report the global C++ flags plus the flags for the active configuration.
set(TREE_REPORTED_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
foreach(config DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
    if(config STREQUAL "DEBUG")
        set(config_flags "${CMAKE_CXX_FLAGS_DEBUG}")
    elseif(config STREQUAL "RELEASE")
        set(config_flags "${CMAKE_CXX_FLAGS_RELEASE}")
    elseif(config STREQUAL "RELWITHDEBINFO")
        set(config_flags "${CMAKE_CXX_FLAGS_RELWITHDEBINFO}")
    else()
        set(config_flags "${CMAKE_CXX_FLAGS_MINSIZEREL}")
    endif()
    string(APPEND TREE_REPORTED_CXX_FLAGS " $<$<CONFIG:${config}>:${config_flags}>")
endforeach()

target_compile_definitions(tree_benchmark PRIVATE
    "TREE_BUILD_TYPE=\"$<CONFIG>\""
    "TREE_CXX_FLAGS=\"${TREE_REPORTED_CXX_FLAGS}\""
)

include(CTest)
if(BUILD_TESTING)
    add_executable(tree_tests tests/tree_tests.cpp)
    target_link_libraries(tree_tests PRIVATE tree_structures)
    add_test(NAME tree_tests COMMAND tree_tests)
endif()
