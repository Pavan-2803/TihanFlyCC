cmake_minimum_required(VERSION 3.16)
project(TihanFlyPP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable warnings (recommended)
if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Threads
find_package(Threads REQUIRED)

# Add transport module
add_subdirectory(Transport)
add_subdirectory(Parser)
add_subdirectory(Link)
add_subdirectory(Vehicle)  
# Main executable
add_executable(TihanFly
    main.cpp
)

target_include_directories(TihanFly PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include     # ASIO
    ${CMAKE_CURRENT_SOURCE_DIR}/mavlink     # MAVLink headers
)

target_link_libraries(TihanFly PRIVATE
    Transport
    Parser
    Link
    Vehicle 
    Threads::Threads
)
enable_testing()
add_subdirectory(Testing)
