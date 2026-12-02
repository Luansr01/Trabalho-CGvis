cmake_minimum_required(VERSION 3.16)
project(steam_aprovacao LANGUAGES CXX)

add_executable(steam_aprovacao
    src/main.cpp
    src/analysis.cpp
    src/chart.cpp
)

target_compile_features(steam_aprovacao PRIVATE cxx_std_17)
set_target_properties(steam_aprovacao PROPERTIES CXX_EXTENSIONS OFF)

if(MSVC)
    target_compile_options(steam_aprovacao PRIVATE /W4 /utf-8)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(steam_aprovacao PRIVATE -Wall -Wextra -Wpedantic)
endif()
