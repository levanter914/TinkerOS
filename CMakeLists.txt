cmake_minimum_required(VERSION 3.10)
project(TinkerOS VERSION 0.2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_executable(tinkeros
    src/main.cpp
    src/Simulator.cpp
    src/MemoryManager.cpp
    src/RRScheduler.cpp
    src/FCFSScheduler.cpp
    src/SJFScheduler.cpp
    src/PriorityScheduler.cpp
)

find_package(Curses REQUIRED)

target_include_directories(tinkeros BEFORE PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CURSES_INCLUDE_DIR}
)

target_link_libraries(tinkeros ${CURSES_LIBRARIES})
