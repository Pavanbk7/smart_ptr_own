cmake_minimum_required(VERSION 3.10)
project(custom_smart_pointers VERSION 1.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Include directories
include_directories(include)

# Main executable
add_executable(smart_ptr_example src/main.cpp)

# Unit tests
add_executable(test_unique_ptr tests/test_unique_ptr.cpp)
add_executable(test_shared_ptr tests/test_shared_ptr.cpp)
add_executable(test_weak_ptr tests/test_weak_ptr.cpp)

# Create a target to run all tests
add_custom_target(run_tests
    COMMAND test_unique_ptr
    COMMAND test_shared_ptr
    COMMAND test_weak_ptr
    DEPENDS test_unique_ptr test_shared_ptr test_weak_ptr
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Running all tests"
)

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Add compile options
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Print configuration
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
