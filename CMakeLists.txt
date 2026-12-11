cmake_minimum_required(VERSION 3.14)
project(FinanceTracker)

add_executable(FinanceTracker src/main.cpp src/track.cpp src/auth.cpp src/hash_func.cpp)
target_include_directories(FinanceTracker PRIVATE include)