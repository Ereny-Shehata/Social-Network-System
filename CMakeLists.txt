cmake_minimum_required(VERSION 3.10)

project(SocialNetwork)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SocialNetwork
    src/main.cpp
    src/App.cpp
    src/SocialNetwork.cpp
)

target_include_directories(SocialNetwork PRIVATE include)