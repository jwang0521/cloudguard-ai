cmake_minimum_required(VERSION 3.16)

project(CloudGuardAI VERSION 0.1.0 LANGUAGES CXX)

# Configure the C++ standard.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Define the monitoring agent executable.
add_executable(cloudguard-agent
    agent/src/main.cpp
)