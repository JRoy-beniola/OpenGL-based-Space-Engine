cmake_minimum_required(VERSION 3.20)
project(solarsys LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_SHARED_LIBS "Build shared libs" OFF)

include(FetchContent)

# GLFW
FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG 3.4
)
FetchContent_MakeAvailable(glfw)

# GLAD 2
FetchContent_Declare(
        glad
        GIT_REPOSITORY https://github.com/Dav1dde/glad.git
        GIT_TAG v2.0.6
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
)
FetchContent_MakeAvailable(glad)

# expose glad_add_library()
add_subdirectory("${glad_SOURCE_DIR}/cmake" glad_cmake)

# generate OpenGL core 3.3 loader into glad-build
glad_add_library(glad STATIC REPRODUCIBLE
        API gl:core=3.3
)

# GLM
FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG 1.0.1
)
FetchContent_MakeAvailable(glm)

file(GLOB SRC CONFIGURE_DEPENDS src/*.cpp)
add_executable(solarsys ${SRC})

target_include_directories(solarsys PRIVATE
        src
        external
)

target_link_libraries(solarsys PRIVATE
        glfw
        glad
        glm::glm
)

add_custom_target(copy_assets ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:solarsys>/assets
)
add_custom_target(copy_shaders ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/shaders $<TARGET_FILE_DIR:solarsys>/shaders
)
add_dependencies(solarsys copy_assets copy_shaders)
