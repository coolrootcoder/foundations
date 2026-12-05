cmake_minimum_required(VERSION 3.20)
project(FoundationEngine LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

# --- Dependencies ---
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL3 REQUIRED IMPORTED_TARGET sdl3)
pkg_check_modules(GLFW3 REQUIRED IMPORTED_TARGET glfw3)
find_package(OpenGL REQUIRED)
find_package(assimp REQUIRED)
find_package(glm REQUIRED)

set(IMGUI_DIR "${PROJECT_SOURCE_DIR}/imgui-master" CACHE PATH "Dear ImGui source directory")
set(GLAD_DIR "${PROJECT_SOURCE_DIR}/glad" CACHE PATH "Generated GLAD v2 directory")

if(NOT EXISTS "${GLAD_DIR}/src/gl.c")
    message(FATAL_ERROR "GLAD v2 missing: expected glad/src/gl.c")
endif()
if(NOT EXISTS "${IMGUI_DIR}/imgui.cpp")
    message(FATAL_ERROR "Dear ImGui missing: expected imgui-master/imgui.cpp")
endif()
if(NOT EXISTS "${PROJECT_SOURCE_DIR}/stbimage.h" AND NOT EXISTS "${PROJECT_SOURCE_DIR}/stb_image.h")
    message(FATAL_ERROR "STB image header missing: expected stbimage.h or stb_image.h in project root")
endif()

# --- Vendor Libraries ---
add_library(my_glad STATIC "${GLAD_DIR}/src/gl.c")
target_include_directories(my_glad PUBLIC "${GLAD_DIR}/include")

add_library(my_imgui STATIC
    "${IMGUI_DIR}/imgui.cpp"
    "${IMGUI_DIR}/imgui_draw.cpp"
    "${IMGUI_DIR}/imgui_tables.cpp"
    "${IMGUI_DIR}/imgui_widgets.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_sdl3.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp"
)
target_include_directories(my_imgui PUBLIC "${IMGUI_DIR}")
target_link_libraries(my_imgui PUBLIC PkgConfig::SDL3 OpenGL::GL)

# --- Shared Engine Configuration ---
add_library(engine_deps INTERFACE)
target_include_directories(engine_deps INTERFACE
    "${PROJECT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
target_link_libraries(engine_deps INTERFACE
    PkgConfig::SDL3
    PkgConfig::GLFW3
    my_glad
    my_imgui
    OpenGL::GL
    glm::glm
    gif
    ${CMAKE_DL_LIBS}
)
if(TARGET assimp::assimp)
    target_link_libraries(engine_deps INTERFACE assimp::assimp)
else()
    target_link_libraries(engine_deps INTERFACE assimp)
endif()

# --- Executables ---
file(GLOB_RECURSE FOUNDATION_GAMEPLAY_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Scripts/*.cpp"
)

add_executable(foundation foundation.cpp ${FOUNDATION_GAMEPLAY_SOURCES})
target_link_libraries(foundation PRIVATE engine_deps)

add_executable(tryagain learn.cpp)
target_link_libraries(tryagain PRIVATE engine_deps)
