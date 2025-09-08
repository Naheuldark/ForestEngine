cmake_minimum_required(VERSION 4.0)
project(ForestEngine VERSION 1.0.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create option to build examples/tests
option(FOREST_ENGINE_BUILD_EXAMPLES "Build Forest Engine examples" OFF)
option(FOREST_ENGINE_BUILD_TESTS "Build Forest Engine tests" OFF)

# ---------------
# Dependencies
# ---------------
include(FetchContent)
set(FETCHCONTENT_QUIET OFF)
set(FETCHCONTENT_UPDATES_DISCONNECTED ON)

# glad
set(glad_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/external/glad)

message(STATUS "Fetching glad...")
add_library(glad STATIC
        ${glad_SOURCE_DIR}/src/glad.c
        ${glad_SOURCE_DIR}/include/glad/glad.h
        ${glad_SOURCE_DIR}/include/KHR/khrplatform.h
)
target_include_directories(glad
        PUBLIC
        $<BUILD_INTERFACE:${glad_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)


# GLFW
message(STATUS "Fetching GLFW...")
FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG origin/master
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(glfw)


# glm
message(STATUS "Fetching GLM...")
FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG origin/master
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(glm)


# imgui
message(STATUS "Fetching ImGui...")
FetchContent_Declare(
        imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG origin/docking
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(imgui)

file(GLOB IMGUI_SRC
        "${imgui_SOURCE_DIR}/*.h"
        "${imgui_SOURCE_DIR}/*.cpp"
        "${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.h"
        "${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp"
        "${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.h"
        "${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp"
)
add_library(imgui STATIC ${IMGUI_SRC})
target_include_directories(imgui
        PUBLIC
        $<BUILD_INTERFACE:${imgui_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include>
)
target_link_libraries(imgui PUBLIC glfw)


# stb
message(STATUS "Fetching STB...")
FetchContent_Declare(
        stb
        GIT_REPOSITORY https://github.com/nothings/stb.git
        GIT_TAG origin/master
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(stb)


# box2d
message(STATUS "Fetching Box2D...")
FetchContent_Declare(
        box2d
        GIT_REPOSITORY https://github.com/erincatto/box2d.git
        GIT_TAG origin/main
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(box2d)


# entt
message(STATUS "Fetching EnTT...")
FetchContent_Declare(
        entt
        GIT_REPOSITORY https://github.com/skypjack/entt.git
        GIT_TAG origin/master
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(entt)


# imguizmo
message(STATUS "Fetching ImGuizmo...")
FetchContent_Declare(
        imguizmo
        GIT_REPOSITORY https://github.com/CedricGuillemet/ImGuizmo.git
        GIT_TAG origin/master
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(imguizmo)

file(GLOB IMGUIZMO_SRC
        "${imguizmo_SOURCE_DIR}/*.h"
        "${imguizmo_SOURCE_DIR}/*.cpp"
)
add_library(imguizmo STATIC ${IMGUIZMO_SRC})
target_include_directories(imguizmo
        PUBLIC
        $<BUILD_INTERFACE:${imguizmo_SOURCE_DIR}>
        $<INSTALL_INTERFACE:include>
)
target_link_libraries(imguizmo PUBLIC imgui)


# yaml-cpp
message(STATUS "Fetching YAML CPP...")
FetchContent_Declare(
        yaml-cpp
        GIT_REPOSITORY https://github.com/jbeder/yaml-cpp.git
        GIT_TAG origin/master
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(yaml-cpp)


# ---------------
# Library
# ---------------
# Define engine source files
set(FOREST_ENGINE_SOURCES
        src/Core/library.cpp
)

set(FOREST_ENGINE_HEADERS
        include/ForestEngine/Core/library.h
)

# Create the engine library
add_library(ForestEngine STATIC
        ${FOREST_ENGINE_SOURCES}
        ${FOREST_ENGINE_HEADERS})

# Set target properties
set_target_properties(ForestEngine PROPERTIES
        OUTPUT_NAME "ForestEngine"
        ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
        LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Include directories
target_include_directories(ForestEngine
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${stb_SOURCE_DIR}
)

# Link libraries
target_link_libraries(ForestEngine
        PRIVATE
        glad
        glfw
        glm
        imgui
        box2d
        EnTT
        imguizmo
        yaml-cpp
)

# Compiler-specific options
target_compile_features(ForestEngine PUBLIC cxx_std_20)
target_compile_options(ForestEngine PRIVATE -Wall -Wextra -Wpedantic)

# Platform-specific linking
target_link_libraries(ForestEngine PRIVATE opengl32)

# Export targets
install(TARGETS ForestEngine glad glfw glm glm-header-only imgui box2d EnTT imguizmo yaml-cpp
        EXPORT ForestEngineTargets
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib
        RUNTIME DESTINATION bin
        INCLUDES DESTINATION include
)

# Install headers
install(DIRECTORY include/ForestEngine
        DESTINATION include
        FILES_MATCHING PATTERN "*.h"
)

# Export configuration
install(EXPORT ForestEngineTargets
        FILE ForestEngineTargets.cmake
        NAMESPACE ForestEngine::
        DESTINATION lib/cmake/ForestEngine
)

# Create config file
include(CMakePackageConfigHelpers)
write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/ForestEngineConfigVersion.cmake"
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
)

configure_package_config_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ForestEngineConfig.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/ForestEngineConfig.cmake"
        INSTALL_DESTINATION lib/cmake/ForestEngine
)

install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/ForestEngineConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/ForestEngineConfigVersion.cmake"
        DESTINATION lib/cmake/ForestEngine
)

# Examples and tests
if (ENGINE_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif ()

if (ENGINE_BUILD_TESTS)
    add_subdirectory(tests)
endif ()