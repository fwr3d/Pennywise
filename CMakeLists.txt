cmake_minimum_required(VERSION 3.10)
project(PennyWise)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set output directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Add executable
add_executable(pennywise
    main.cpp
    Transaction.cpp
    Budget.cpp
    MoneyManager.cpp
)

# Set compiler flags for better warnings
if(MSVC)
    target_compile_options(pennywise PRIVATE /W4)
else()
    target_compile_options(pennywise PRIVATE -Wall -Wextra -Wpedantic)
endif()

# For Windows, link with additional libraries if needed
if(WIN32)
    # No additional libraries needed for this project
endif()

# Optional: Set debug/release configurations
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(pennywise PRIVATE DEBUG)
endif()

# Print build information
message(STATUS "Building Penny-Wise Money Manager")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
