# CMakeLists.txt главной директории проекта "lazy_future".

cmake_minimum_required(VERSION 4.3)

project(lazy_future)

# настраиваем стандарт языка C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(future
    src/main.cpp
    src/Future.h
)
