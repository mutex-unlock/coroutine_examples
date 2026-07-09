# CMakeLists.txt главной директории проекта "run_on_thread".

cmake_minimum_required(VERSION 4.3)

project(run_on_thread)

# настраиваем стандарт языка C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(run_on_thread
    src/main.cpp
    src/Job.h
)
