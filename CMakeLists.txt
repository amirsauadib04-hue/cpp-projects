cmake_minimum_required(VERSION 3.20)

project(StepSeyed)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(
    StepSeyed
    src/main.cpp
    src/Heroes.cpp
    src/player.cpp
    src/random.cpp
    src/GameManager.cpp
)