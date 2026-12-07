cmake_minimum_required(VERSION 3.15)
project(projectX LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(tree_lib)


add_executable(app
    main/main.cpp
    gui/ui_logic/tree_operations.cpp
    gui/console_ui.cpp
    gui/tree_visualizer.cpp
)

target_include_directories(app PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(app PRIVATE ternary_tree)

include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)


add_executable(ternary_tree_tests
    tests/ternary_tree_memory_tests.cpp
    tests/ternary_tree_basic_tests.cpp
    tests/ternary_tree_remove_tests.cpp
    tests/ternary_tree_traversal_tests.cpp
    tests/ternary_tree_functional_tests.cpp
    tests/ternary_tree_serialization_tests.cpp
    tests/ternary_tree_subtree_tests.cpp
    tests/ternary_tree_stress_tests.cpp
    gui/ui_logic/tree_operations.cpp
)

target_include_directories(ternary_tree_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/tests
)

target_link_libraries(ternary_tree_tests PRIVATE
    ternary_tree
    GTest::gtest_main
)

enable_testing()
include(GoogleTest)
gtest_discover_tests(ternary_tree_tests DISCOVERY_MODE PRE_TEST)


add_executable(bench
    benchmarks/tree_benchmark.cpp
)

target_link_libraries(bench PRIVATE ternary_tree)