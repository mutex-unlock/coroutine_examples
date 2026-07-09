# CMakeLists.txt главной директории проекта "suspend_types".

cmake_minimum_required(VERSION 4.3)

project(suspend_types)

# настраиваем стандарт языка C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(suspend_types
    src/main.cpp
    src/Job.h
)
