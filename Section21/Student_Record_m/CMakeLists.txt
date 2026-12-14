cmake_minimum_required(VERSION 3.10)
project(StudentRecords C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(student_records
    src/main.c
    src/student.c
    src/storage.c
    src/input.c)

target_include_directories(student_records PRIVATE include)
target_compile_options(student_records PRIVATE -Wall -Wextra -Wpedantic -g)
