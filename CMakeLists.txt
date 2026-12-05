cmake_minimum_required(VERSION 3.16)

option(LIBROMFS_PROJECT_NAME "Project name" "")
option(LIBROMFS_RESOURCE_LOCATION "Resource location" "")
option(LIBROMFS_COMPRESS_RESOURCES "If resources should be zlib compressed" ON)
set(LIBROMFS_GENERATOR_EMULATOR "" CACHE STRING "Command used to run cross-compiled resource generators")
option(LIBROMFS_USE_EMBED "If #embed should be used for resource inclusion" ON)

if (NOT LIBROMFS_PROJECT_NAME)
    message(FATAL_ERROR "LIBROMFS_PROJECT_NAME is not set")
endif ()

if (NOT LIBROMFS_RESOURCE_LOCATION)
    message(FATAL_ERROR "LIBROMFS_RESOURCE_LOCATION is not set")
endif ()

project(libromfs_base-${LIBROMFS_PROJECT_NAME})

if (LIBROMFS_USE_EMBED)
    include(CheckCXXSourceCompiles)
    check_cxx_source_compiles("
        #ifndef __has_embed
        #error No embed support
        #endif
        int main() { return 0; }
    " LIBROMFS_TARGET_HAS_EMBED)
endif()

# Make sure libromfs is configured correctly
if (NOT DEFINED LIBROMFS_RESOURCE_LOCATION)
    message(FATAL_ERROR "To use libromfs, please point the variable LIBROMFS_RESOURCE_LOCATION to a valid folder path")
endif ()

set(LIBROMFS_LIBRARY libromfs-${LIBROMFS_PROJECT_NAME} PARENT_SCOPE)

set(LIBROMFS_USE_ZLIB OFF)
if (LIBROMFS_COMPRESS_RESOURCES)
    if (CMAKE_CROSSCOMPILING)
        # The host generator cannot link against the target's zlib.
        message(WARNING "RomFS compression is not supported when cross-compiling. Resulting RomFS will NOT be compressed.")
    else()
        find_package(ZLIB QUIET)
        if (ZLIB_FOUND)
            set(LIBROMFS_USE_ZLIB ON)
        else()
            message(WARNING "Requested RomFS to be compressed but zlib is unavailable! Resulting RomFS will NOT be compressed.")
        endif()
    endif()
endif()

# Add libromfs components
add_subdirectory(generator)
add_subdirectory(lib)
