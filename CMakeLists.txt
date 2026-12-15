cmake_minimum_required(VERSION 3.20)
project(FreeDFD VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(FREEDFD_LANGUAGE "SPANISH" CACHE STRING "Idioma del motor: SPANISH o PORTUGUESE")
set_property(CACHE FREEDFD_LANGUAGE PROPERTY STRINGS SPANISH PORTUGUESE)

option(FREEDFD_BUILD_CLI "Compilar ejecutable CLI" ON)
option(FREEDFD_BUILD_TESTS "Compilar suite de pruebas CTest" ON)
option(FREEDFD_USE_READLINE "Usar GNU readline en CLI" OFF)

add_library(freedfd_core STATIC
    src/core/engine.cpp
    src/core/numeric.cpp
    src/core/lexer/token.cpp
    src/core/lexer/tokeniza.cpp
    src/core/eval/evaluacion.cpp
    src/core/eval/lista-expresiones.cpp
    src/core/eval/operador.cpp
    src/core/eval/funcion.cpp
    src/core/runtime/arreglos.cpp
    src/core/runtime/variables.cpp
    src/core/runtime/variable-o-vector.cpp
    src/core/runtime/tabla-simbolos.cpp
    src/core/runtime/entorno-ejecucion.cpp
    src/core/runtime/global_state.cpp
    src/core/model/objetos-ejecucion.cpp
    src/core/model/diagrama.cpp
    src/core/io/dfd_serializer.cpp
    src/core/diagnostics/errores.cpp
    src/utils/dfd-wrappers.cpp
)

target_include_directories(freedfd_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/lexer
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/eval
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/runtime
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/model
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/io
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/diagnostics
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils
)

if(FREEDFD_LANGUAGE STREQUAL "PORTUGUESE")
    target_compile_definitions(freedfd_core PUBLIC __DFD__PORTUGUESE__=1)
else()
    target_compile_definitions(freedfd_core PUBLIC __DFD__SPANISH__=1)
endif()

# Flags estrictos para IEEE 754 (evitar reasociación -ffast-math y garantizar precisión)
if(MSVC)
    target_compile_definitions(freedfd_core PUBLIC _CRT_SECURE_NO_WARNINGS)
    target_compile_options(freedfd_core PRIVATE /W4 /permissive- /utf-8 /fp:precise)
else()
    target_compile_options(freedfd_core PRIVATE -Wall -Wextra -fno-fast-math -frounding-math)
    if(NOT WIN32)
        target_link_libraries(freedfd_core PUBLIC m)
    endif()
endif()

if(FREEDFD_BUILD_CLI)
    add_executable(freedfd_cli src/cli/main.cpp)
    target_link_libraries(freedfd_cli PRIVATE freedfd_core)

    if(FREEDFD_USE_READLINE)
        find_library(READLINE_LIB readline)
        if(READLINE_LIB)
            target_compile_definitions(freedfd_cli PRIVATE HAVE_READLINE=1)
            target_link_libraries(freedfd_cli PRIVATE ${READLINE_LIB})
        endif()
    endif()
endif()

if(FREEDFD_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()