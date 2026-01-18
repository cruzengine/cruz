cmake_minimum_required(VERSION 4.1)
project(CruzCore VERSION 1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ▰▰▰▰▰▰▰▰ COLLECTING SOURCE FILES ▰▰▰▰▰▰▰▰
file(GLOB_RECURSE CORE_SOURCES
    src/cruz/core/*.cpp
)

if(NOT CORE_SOURCES)
    message(FATAL_ERROR "No source files found in src/")
endif()

add_library(CruzCore STATIC ${CORE_SOURCES})

# Ustawiamy katalogi nagłówków (tylko include)
target_include_directories(CruzCore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include/public
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include/private
)

# ▰▰▰▰▰▰▰▰ EMSCRIPTEN ▰▰▰▰▰▰▰▰
if(EMSCRIPTEN)
    message("COMPILING USING EMSCRIPTEN")

    target_compile_definitions(CruzCore PUBLIC EMSCRIPTEN)

    add_subdirectory(src/cruz/rendering/backends/webgl)
    add_subdirectory(src/cruz/platform/web)
    target_link_libraries(CruzCore PUBLIC BackendWebGL WebPlatform)

    if(DEFINED ENV{EMSDK})
        message("Emscripten SDK detected at: $ENV{EMSDK}")
        target_include_directories(CruzCore PUBLIC $ENV{EMSDK}/upstream/emscripten/cache/sysroot/include)
    endif()

# ▰▰▰▰▰▰▰▰ DESKTOP ▰▰▰▰▰▰▰▰
else()
    target_compile_definitions(CruzCore PUBLIC GLFW_INCLUDE_NONE)
    find_package(glfw3 CONFIG REQUIRED)
    add_subdirectory(${CMAKE_SOURCE_DIR}/thirdparty/glad glad)
    add_subdirectory(src/cruz/rendering/backends/opengl)
    add_subdirectory(src/cruz/platform/win32)

    target_link_libraries(CruzCore PUBLIC glfw glad BackendOpenGL WindowsPlatform)
endif()

# ▰▰▰▰▰ GLOBAL DEPENDENCIES ▰▰▰▰▰
if(EMSCRIPTEN)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -s USE_LIBPNG=1 -sUSE_ZLIB=1")
    target_link_libraries(CruzCore PUBLIC png z)
else()
    find_package(PNG REQUIRED)
    target_link_libraries(CruzCore PUBLIC PNG::PNG)
endif()

# ▰▰▰▰▰ RENDERERS ▰▰▰▰▰
add_subdirectory(src/cruz/rendering/renderers/primitive)
target_link_libraries(CruzCore PUBLIC PrimitiveRenderer)
