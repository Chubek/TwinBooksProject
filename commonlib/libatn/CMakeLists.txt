cmake_minimum_required(VERSION 3.16)

project(libatn VERSION 0.1.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
option(LIBATN_BUILD_DOCS "Build documentation with Doxygen" ON)

add_library(libatn
    src/atn/atn.c
    src/atn/atn_callbac.c
    src/atn/atn_config.c
    src/atn/atn_simulator.c
    src/atn/atn_state.c
    src/atn/atn_transition.c
    src/atn/bitset.c
    src/atn/dfa.c
    src/atn/dfa_state.c
    src/atn/error_strategy.c
    src/atn/hashmap.c
    src/atn/parse_rule_context.c
    src/atn/parse_tree.c
    src/atn/parser.c
    src/atn/prdiction_context.c
    src/atn/prediction_context_cache.c
    src/atn/token.c
    src/atn/token_stream.c
    src/atn/vocaulary.c
)

add_library(libatn::libatn ALIAS libatn)

target_include_directories(libatn
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

if (MSVC)
    target_compile_options(libatn PRIVATE /W4)
else()
    target_compile_options(libatn PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(libatn_smoke
    tests/smoke.c
)
target_link_libraries(libatn_smoke PRIVATE libatn)

enable_testing()
add_test(NAME smoke COMMAND libatn_smoke)

install(
    TARGETS libatn
    EXPORT libatnTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(
    DIRECTORY include/atn
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.h"
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/libatnConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/libatnConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/libatnConfig.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libatn
)

install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/libatnConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/libatnConfigVersion.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libatn
)

install(
    EXPORT libatnTargets
    FILE libatnTargets.cmake
    NAMESPACE libatn::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libatn
)

install(
    FILES "${CMAKE_CURRENT_SOURCE_DIR}/libatn.pc"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig
)

if (LIBATN_BUILD_DOCS)
    add_subdirectory(doc)
endif ()
