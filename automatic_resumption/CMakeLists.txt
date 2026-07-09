# CMakeLists.txt главной директории проекта "automatic_resumption".

cmake_minimum_required(VERSION 4.3)

project(automatic_resumption)

# настраиваем стандарт языка C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(automatic_resumption
    src/main.cpp
    src/Job.h
)
