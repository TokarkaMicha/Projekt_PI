cmake_minimum_required(VERSION 3.16)
project(PiNumericalIntegration LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_executable(pi_monte_carlo_integral
    main.cpp
)

target_link_libraries(pi_monte_carlo_integral PRIVATE Threads::Threads)
