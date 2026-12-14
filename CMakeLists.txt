cmake_minimum_required(VERSION 3.16)

project(CloudGuardAI VERSION 0.1.0 LANGUAGES CXX)

# Configure the C++ standard.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find threading dependencies.
find_package(Threads REQUIRED)

# Define the monitoring agent executable.
add_executable(cloudguard-agent
    agent/src/main.cpp
    agent/src/cpu_monitor.cpp
)

# Configure header search paths.
target_include_directories(cloudguard-agent PRIVATE
    agent/include
)

# Link threading dependencies.
target_link_libraries(cloudguard-agent PRIVATE
    Threads::Threads
)