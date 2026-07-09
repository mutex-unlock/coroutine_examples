# CMakeLists.txt главной директории проекта "coroutine_event".

cmake_minimum_required(VERSION 4.3)

project(coroutine_event)

# настраиваем стандарт языка C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(coroutine_event
    src/main.cpp
    src/Event.h
    src/Event.cpp
)
