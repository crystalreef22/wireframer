cmake_minimum_required(VERSION 3.24)

project(rasterizerla LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
add_subdirectory(SDL EXCLUDE_FROM_ALL)

set(imgui_external_SOURCE_DIR imgui)

add_library(imgui
        ${imgui_external_SOURCE_DIR}/imgui.cpp
        ${imgui_external_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_external_SOURCE_DIR}/imgui_demo.cpp
        ${imgui_external_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_external_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_external_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
        ${imgui_external_SOURCE_DIR}/backends/imgui_impl_sdlrenderer3.cpp
        ${imgui_external_SOURCE_DIR}/misc/cpp/imgui_stdlib.cpp



)
target_include_directories(imgui PUBLIC ${imgui_external_SOURCE_DIR})
target_include_directories(imgui PUBLIC ${imgui_external_SOURCE_DIR}/backends)
target_include_directories(imgui PUBLIC ${imgui_external_SOURCE_DIR}/misc/cpp)
target_link_libraries(imgui PRIVATE SDL3::SDL3)

add_executable(rasterizerla main.cpp
    rasterizer.h rasterizer.cpp
    vec.hpp matrix.hpp
)

set_target_properties(rasterizerla PROPERTIES
    MACOSX_BUNDLE_BUNDLE_NAME rasterizerla
    MACOSX_BUNDLE_GUI_IDENTIFIER com.cryref.Wireframer
    MACOSX_BUNDLE TRUE
)

target_link_libraries(rasterizerla PRIVATE SDL3::SDL3)
target_link_libraries(rasterizerla PRIVATE imgui)

target_compile_options(rasterizerla PRIVATE
    -Wall
    -Wuninitialized
)


include(GNUInstallDirs)
install(TARGETS rasterizerla
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
