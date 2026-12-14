
cmake_minimum_required(VERSION 3.16)

project(CloudGuardAI VERSION 0.1.0 LANGUAGES CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Dependencies
find_package(Threads REQUIRED)

# Monitoring agent executable
add_executable(cloudguard-agent
    agent/src/main.cpp
    agent/src/cpu_monitor.cpp
    agent/src/memory_monitor.cpp
)

# Header directories
target_include_directories(cloudguard-agent PRIVATE
    agent/include
)

# Link dependencies
target_link_libraries(cloudguard-agent PRIVATE
    Threads::Threads
)
