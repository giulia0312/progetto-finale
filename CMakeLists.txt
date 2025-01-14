#AUTRICE: Tamburrano Giulia, 2101755

cmake_minimum_required(VERSION 3.20 FATAL_ERROR)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_FLAGS "-O2")
project(DomoticSystem)

include_directories(include)

add_library(${PROJECT_NAME}
  src/MyTime.cpp
  src/HomeSystem.cpp
  src/Device.cpp
  src/M.cpp
  src/CP.cpp
)

add_executable(main
  src/main.cpp
)

target_link_libraries(main ${PROJECT_NAME})
