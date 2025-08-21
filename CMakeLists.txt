cmake_minimum_required(VERSION 4.0)
project(onyxfs C)

set(CMAKE_C_STANDARD 11)

include_directories(disk)

add_executable(onyxfs
        disk/disk.c
        disk/disk.h)
