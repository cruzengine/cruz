# ▰▰▰▰▰▰▰▰▰▰▰ PROJECT SETUP ▰▰▰▰▰▰▰▰▰▰▰
cmake_minimum_required(VERSION 3.21)
project(CruzCore VERSION 1.0)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰ VCPKG ▰▰▰▰▰▰▰▰▰▰▰▰▰▰▰
set(VCPKG_TARGET_TRIPLET "x64-windows-static")
set(CMAKE_TOOLCHAIN_FILE "D:/vcpkg/scripts/buildsystems/vcpkg.cmake")

# ▰▰▰▰▰▰ COLLECTING SOURCE FILES ▰▰▰▰▰▰
file(GLOB_RECURSE CORE_SOURCES src/cruz/core/*.cpp src/cruz/core/*.h)
if(NOT CORE_SOURCES)
    message(FATAL_ERROR "No source files found in cruz-core/src")
endif()

add_library(CruzCore STATIC ${CORE_SOURCES})
target_include_directories(CruzCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# ▰▰▰▰▰▰▰▰▰▰▰▰ EMSCRIPTEN ▰▰▰▰▰▰▰▰▰▰▰▰
if(EMSCRIPTEN)
    get_filename_component(EMSCRIPTEN_INCLUDE "${CMAKE_SOURCE_DIR}/../thirdparty/upstream/emscripten/cache/sysroot/include" ABSOLUTE)
    target_include_directories(CruzCore PUBLIC "${EMSCRIPTEN_INCLUDE}")
    target_compile_definitions(CruzCore PUBLIC EMSCRIPTEN)

    add_subdirectory(src/cruz/rendering/backends/webgl)
    add_subdirectory(src/cruz/platform/web)

    target_link_libraries(CruzCore PUBLIC BackendWebGL WebPlatform)

# ▰▰▰▰▰▰▰▰▰▰▰▰▰ DESKTOP ▰▰▰▰▰▰▰▰▰▰▰▰▰
else()
    target_compile_definitions(CruzCore PUBLIC GLFW_INCLUDE_NONE)
    find_package(glfw3 CONFIG REQUIRED)
    find_package(PNG CONFIG REQUIRED)
    add_subdirectory(${CMAKE_SOURCE_DIR}/thirdparty/glad glad)
    add_subdirectory(src/cruz/rendering/backends/opengl)
    add_subdirectory(src/cruz/platform/win32)
    
    target_link_libraries(CruzCore PUBLIC glfw glad PNG::PNG BackendOpenGL WindowsPlatform)
endif()

# ▰▰▰▰▰▰▰▰▰▰▰ RENDERERS ▰▰▰▰▰▰▰▰▰▰▰
add_subdirectory(src/cruz/rendering/renderers/primitive)
target_link_libraries(CruzCore PUBLIC PrimitiveRenderer)
