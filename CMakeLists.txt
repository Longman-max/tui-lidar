cmake_minimum_required(VERSION 3.16...3.27)
project(tui_lidar_parser LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# Fetch Rerun C++ SDK using official archive URL
FetchContent_Declare(
    rerun_sdk
    URL https://github.com/rerun-io/rerun/releases/download/0.16.0/rerun_cpp_sdk.zip
)
FetchContent_MakeAvailable(rerun_sdk)

add_executable(tui_lidar_parser src/main.cpp)

# Add include directory
target_include_directories(tui_lidar_parser PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Link the Rerun SDK against our target executable
target_link_libraries(tui_lidar_parser PRIVATE rerun_sdk)
