cmake_minimum_required(VERSION 3.15...4.0)
project(${SKBUILD_PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Python 3.10 REQUIRED
    COMPONENTS Interpreter Development.Module
    OPTIONAL_COMPONENTS Development.SABIModule
)

find_package(nanobind CONFIG REQUIRED)

# --- xatlas: third-party library, built as a static library
set(XATLAS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/extern/xatlas/source/xatlas)

add_library(xatlas STATIC ${XATLAS_DIR}/xatlas.cpp)
set_target_properties(xatlas PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(xatlas PUBLIC ${XATLAS_DIR})

# --- Python extension module
nanobind_add_module(_core src/bindings/bindings.cpp)
target_link_libraries(_core PRIVATE xatlas)
install(TARGETS _core DESTINATION ${SKBUILD_PROJECT_NAME})
