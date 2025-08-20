cmake_minimum_required(VERSION 3.16)

project(Logger LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_SHARED_LIBS "Build using shared libraries" ON)

add_library(Logger
    Logger.cpp
    Logger.h
    LogLevel.h
    ILogWriter.h
    FileLogWriter.h FileLogWriter.cpp
    SocketLogWriter.h SocketLogWriter.cpp
)

target_include_directories(Logger
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

