# Файл сборки CMake: описывает цель chessgame и список исходных файлов.
cmake_minimum_required(VERSION 3.16)

project(chessgame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(chessgame
    src/main.cpp
    src/Board.cpp
    src/Factory.cpp
    src/Game.cpp
    src/Interpreter.cpp
    src/Observers.cpp
    src/Piece.cpp
    src/Rules.cpp
    src/Types.cpp
)

target_include_directories(chessgame PRIVATE include)
