cmake_minimum_required(VERSION 3.16)

project(log_app LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(log_app main.cpp)

# Линкуем с библиотекой Logger
target_link_libraries(log_app PRIVATE Logger)
