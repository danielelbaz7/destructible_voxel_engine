cmake_minimum_required(VERSION 3.29)
project(destructible_voxel_engine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Vulkan REQUIRED)

add_executable(destructible_voxel_engine main.cpp)
target_link_libraries(destructible_voxel_engine PRIVATE Vulkan::Vulkan)
