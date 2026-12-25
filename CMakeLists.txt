cmake_minimum_required(VERSION 3.16)
project(FinanceTracker LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(FinanceTracker
    src/main.cpp
    src/auth.cpp
    src/hash_func.cpp
    src/track.cpp
    src/charts.cpp
    src/login_window.cpp
    src/main_window.cpp
    include/models.h
    include/track.h
    include/charts.h
    include/login_window.h
    include/main_window.h
)

target_include_directories(FinanceTracker PRIVATE include)
target_link_libraries(FinanceTracker PRIVATE Qt6::Widgets)

if(WIN32)
    set_target_properties(FinanceTracker PROPERTIES WIN32_EXECUTABLE TRUE)
endif()
