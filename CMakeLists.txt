cmake_minimum_required(VERSION 3.16)

project(rasterizerla LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(rasterizerla main.cpp)

include(GNUInstallDirs)
install(TARGETS rasterizerla
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
