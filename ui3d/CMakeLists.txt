cmake_minimum_required(VERSION 3.16)
project(sc5_ui3d_phase3 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
FetchContent_Declare(glfw GIT_REPOSITORY https://github.com/glfw/glfw.git GIT_TAG 3.3.9)
FetchContent_MakeAvailable(glfw)

set(GLAD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party/glad)
if(NOT EXISTS ${GLAD_DIR}/src/glad.c)
  message(FATAL_ERROR "Generate glad first: python3 -m glad --profile=core --api=gl=3.3 --generator=c --out-path=ui3d/third_party/glad")
endif()

add_library(glad_local STATIC ${GLAD_DIR}/src/glad.c)
target_include_directories(glad_local PUBLIC ${GLAD_DIR}/include)

add_executable(ui3d_phase3 src/main.cpp)
target_include_directories(ui3d_phase3 PRIVATE ${GLAD_DIR}/include)
target_link_libraries(ui3d_phase3 PRIVATE glfw glad_local)
find_package(OpenGL REQUIRED)
target_link_libraries(ui3d_phase3 PRIVATE OpenGL::GL)

add_custom_command(TARGET ui3d_phase3 POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_CURRENT_SOURCE_DIR}/shaders $<TARGET_FILE_DIR:ui3d_phase3>/shaders)
