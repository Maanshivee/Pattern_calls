cmake_minimum_required(VERSION 3.10)
project(PatternProject)

set(CMAKE_CXX_STANDARD 17)

# Include headers
include_directories(inc)

# Source files
set(SOURCES
    src/PatternStore.cpp
    src/SearchUI.cpp
)

# Application executable
add_executable(pattern_app
    src/main.cpp
    ${SOURCES}
)

# Unit tests (simple assert-based)
add_executable(pattern_tests
    tests/test_patterns.cpp
    ${SOURCES}
)