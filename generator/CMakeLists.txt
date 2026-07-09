# CMakeLists.txt главной директории проекта "generator".

cmake_minimum_required(VERSION 4.3)

project(generator)

# настраиваем стандарт языка C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(generator
    src/main.cpp
    src/Generator.h
)
