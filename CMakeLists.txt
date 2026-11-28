cmake_minimum_required(VERSION 3.16)

project(chip8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(chip8 main.cpp
    chip8.h chip8.cpp
)

include(GNUInstallDirs)
install(TARGETS chip8
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
