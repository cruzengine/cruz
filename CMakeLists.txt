cmake_minimum_required(VERSION 3.15)
project(CruzKernel VERSION 1.0)

set(CRUZ_HOME $ENV{CRUZ_HOME})
set(CRUZ_PLUGINSDK $ENV{CRUZ_PLUGINSDK})
include("${CRUZ_PLUGINSDK}/cmake/plugin.cmake")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

CRUZ_REGISTER_PLUGIN(${PROJECT_NAME})
CRUZ_REGISTER_PLUGIN_SHARED(${PROJECT_NAME})

CRUZ_LOAD_PLUGIN(CruzRendering ${PROJECT_NAME})
CRUZ_LOAD_PLUGIN_SHARED(CruzRendering ${PROJECT_NAME})

CRUZ_LOAD_PLUGIN(glfw ${PROJECT_NAME})
CRUZ_LOAD_PLUGIN_SHARED(glfw ${PROJECT_NAME})

CRUZ_LOAD_PLUGIN(CruzWin32Platform ${PROJECT_NAME})
CRUZ_LOAD_PLUGIN_SHARED(CruzWin32Platform ${PROJECT_NAME})

foreach(TARGET_VARIANT ${PROJECT_NAME} "${PROJECT_NAME}_shared")
    if(NOT TARGET ${TARGET_VARIANT})
        continue()
    endif()

    target_include_directories(${TARGET_VARIANT} PUBLIC
        src/rendering/backends/opengl
        src/rendering/backends/webgl
        src/rendering/renderers/primitive
    )

    if(EMSCRIPTEN)
        message("COMPILING ${TARGET_VARIANT} USING EMSCRIPTEN")
        target_compile_definitions(${TARGET_VARIANT} PUBLIC EMSCRIPTEN)
        
        if(DEFINED ENV{EMSDK})
            target_include_directories(${TARGET_VARIANT} PUBLIC
                $ENV{EMSDK}/upstream/emscripten/cache/sysroot/include
            )
        endif()
        
        target_compile_options(${TARGET_VARIANT} PRIVATE -s USE_LIBPNG=1 -s USE_ZLIB=1)
        target_link_libraries(${TARGET_VARIANT} PUBLIC png z)
    else()
        target_compile_definitions(${TARGET_VARIANT} PUBLIC GLFW_INCLUDE_NONE)
        
        find_package(glfw3 CONFIG REQUIRED)
        find_package(PNG REQUIRED)
        
        if(NOT TARGET glad)
            add_subdirectory(thirdparty/glad)
        endif()

        target_link_libraries(${TARGET_VARIANT} PUBLIC
            glfw
            glad
            PNG::PNG
        )
    endif()
endforeach()