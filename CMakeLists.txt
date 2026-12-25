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
target_compile_definitions(_core PRIVATE VERSION_INFO=${SKBUILD_PROJECT_VERSION})
install(TARGETS _core DESTINATION ${SKBUILD_PROJECT_NAME})

# --- Type stub for IDE completion
set(STUB_FILE ${CMAKE_CURRENT_SOURCE_DIR}/src/xatlas_nb/_core.pyi)
nanobind_add_stub(_core_stub
    MODULE _core
    OUTPUT ${STUB_FILE}
    PYTHON_PATH $<TARGET_FILE_DIR:_core>
    DEPENDS _core
    PATTERN_FILE ${CMAKE_CURRENT_SOURCE_DIR}/stub_pattern.txt
)
install(FILES ${STUB_FILE} DESTINATION ${SKBUILD_PROJECT_NAME})
