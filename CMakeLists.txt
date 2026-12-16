cmake_minimum_required(VERSION 3.26)
project(Maxsometr LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "Static libraries" FORCE)

FetchContent_Declare(
    sfml
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        3.0.1
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(sfml)

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG        v1.91.9b
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(imgui)

set(IMGUI_SFML_FIND_SFML OFF CACHE BOOL "" FORCE)
set(IMGUI_DIR ${imgui_SOURCE_DIR} CACHE PATH "" FORCE)

FetchContent_Declare(
    imgui_sfml
    GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
    GIT_TAG        v3.0
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(imgui_sfml)

file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
file(GLOB_RECURSE FOLDER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Characters/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Items/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Player/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Game/*.cpp"
)
list(APPEND SOURCES ${FOLDER_SOURCES})

file(GLOB HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.hpp" "${CMAKE_CURRENT_SOURCE_DIR}/*.h")
file(GLOB_RECURSE FOLDER_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Characters/*.hpp" "${CMAKE_CURRENT_SOURCE_DIR}/Characters/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/Items/*.hpp" "${CMAKE_CURRENT_SOURCE_DIR}/Items/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/Player/*.hpp" "${CMAKE_CURRENT_SOURCE_DIR}/Player/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/Game/*.hpp" "${CMAKE_CURRENT_SOURCE_DIR}/Game/*.h"
)
list(APPEND HEADERS ${FOLDER_HEADERS})

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    ImGui-SFML::ImGui-SFML
)
