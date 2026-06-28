cmake_minimum_required(VERSION 4.3)
project(pinstr VERSION 1.0 DESCRIPTION "The string library for pinpal" LANGUAGES C)
include(GNUInstallDirs)

# ---------------------------------------------------------------------
# Dependencies
# ---------------------------------------------------------------------
find_package(pinlog REQUIRED)
find_package(pinmem REQUIRED)


# ---set(CMAKE_SKIP_BUILD_RPATH FALSE)                    # keep build RPATH
set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)             # use install RPATH during build
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)          # add linked directories

# Build-time: look in current build dir (for libpinmem) and in pinlog's location
set(CMAKE_BUILD_RPATH 
    "${CMAKE_CURRENT_BINARY_DIR}:$<TARGET_FILE_DIR:pinlog::pinlog>:${CMAKE_CURRENT_BINARY_DIR}:$<TARGET_FILE_DIR:pinmem::pinmem>"
)


# For pinmem, Set to 0 when compiling for production
add_compile_definitions(PINMEM_DEBUG=1 PINMEM_DEBUG_ALLOCATION_ATTEMPT=1)

# Install-time: look in the standard library install directory
set(CMAKE_INSTALL_RPATH 
    "${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_LIBDIR}"
)


# Libraries
# ---------------------------------------------------------------------
add_library(pinstr SHARED src/pinstr.c)

add_library(pinstr_static STATIC src/pinstr.c)

set_target_properties(pinstr PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    PUBLIC_HEADER include/pinstr/pinstr.h)


set_target_properties(pinstr_static PROPERTIES
    OUTPUT_NAME pinstr 
    CLEAN_DIRECT_OUTPUT 1)

target_link_libraries(pinstr PUBLIC pinlog pinmem)
target_link_libraries(pinstr_static PUBLIC pinlog pinmem)

target_include_directories(pinstr PRIVATE include/)
target_include_directories(pinstr_static PRIVATE include/)

# ---------------------------------------------------------------------
# Examples (build only, not installed)
# ---------------------------------------------------------------------
add_executable(example example.c)
target_link_libraries(example pinstr)
target_include_directories(example PRIVATE include)

# ---------------------------------------------------------------------
# pkg-config files (optional, for legacy use)
# ---------------------------------------------------------------------
configure_file(pinstr.pc.in pinstr.pc @ONLY)

# ---------------------------------------------------------------------
# Installation
# ---------------------------------------------------------------------
install(TARGETS pinstr pinstr_static
    EXPORT pinstrTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}   # for static libraries
    PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/pinstr/
)

install(FILES ${CMAKE_BINARY_DIR}/pinstr.pc
    DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/pkgconfig)

# ---------------------------------------------------------------------
# CMake package configuration (for find_package)
# ---------------------------------------------------------------------
include(CMakePackageConfigHelpers)

# Generate version file
write_basic_package_version_file(
    ${CMAKE_BINARY_DIR}/pinstrConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

# Create a config file template
set(CONFIG_TEMPLATE ${CMAKE_BINARY_DIR}/pinstrConfig.cmake.in)
file(WRITE ${CONFIG_TEMPLATE}
"@PACKAGE_INIT@

# Find our dependency
find_package(pinlog REQUIRED)
find_package(pinmem REQUIRED)

# Import targets
include(\${CMAKE_CURRENT_LIST_DIR}/pinstrTargets.cmake)

# Provide convenience aliases (optional)
if(NOT TARGET pinstr::pinstr)
    add_library(pinstr::pinstr ALIAS pinstr)
endif()
")

# Configure the file (this substitutes @PACKAGE_INIT@ and paths)
configure_package_config_file(
    ${CONFIG_TEMPLATE}
    ${CMAKE_BINARY_DIR}/pinstrConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/pinstr
    PATH_VARS CMAKE_INSTALL_PREFIX
)

# Install config and version files
install(FILES
    ${CMAKE_BINARY_DIR}/pinstrConfig.cmake
    ${CMAKE_BINARY_DIR}/pinstrConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/pinstr
)

# Export the targets (so they become imported targets for consumers)
install(EXPORT pinstrTargets
    FILE pinstrTargets.cmake
    NAMESPACE pinstr::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/pinstr
)

# (Optional) Export from build tree for testing
export(EXPORT pinstrTargets
    FILE ${CMAKE_BINARY_DIR}/pinstrTargets.cmake
    NAMESPACE pinstr::
)
