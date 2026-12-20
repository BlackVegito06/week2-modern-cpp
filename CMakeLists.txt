cmake_minimum_required(VERSION 3.16)
project(Week2ModernCpp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic -Werror)

option(ENABLE_SANITIZERS "Enable ASan and UBSan" ON)
if(ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -g)
    add_link_options(-fsanitize=address,undefined)
endif()

add_executable(dynamic_array task_2_2/main.cpp)
add_executable(legacy_inventory task_2_1/legacy_inventory.cpp)


add_executable(log_analyzer task_2_3/log_analyzer.cpp)
