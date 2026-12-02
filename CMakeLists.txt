cmake_minimum_required(VERSION 3.20)
project(soundpreviewer CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(soundpreviewer src/main.cpp 
                              src/miniaudio_impl.cpp 
                              src/UI.cpp 
                              src/FileManager.cpp
                              src/AudioWorker.cpp)

find_package(Threads REQUIRED)
find_package(Curses REQUIRED)
target_include_directories(soundpreviewer PRIVATE third_party ${CURSES_INCLUDE_DIRS})
target_link_libraries(soundpreviewer PRIVATE Threads::Threads ${CMAKE_Dl_LIBS} ${CURSES_LIBRARIES})
