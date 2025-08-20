cmake_minimum_required(VERSION 3.16)
project(MyLoggingProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Подключение подпроектолв
add_subdirectory(Logger)
add_subdirectory(log_app)
