cmake_minimum_required(VERSION 3.16)
project(libromfs-tests LANGUAGES CXX)

set(LIBROMFS_PROJECT_NAME test)
set(LIBROMFS_RESOURCE_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/resources")
add_subdirectory(.. libromfs)

enable_testing()
add_executable(romfs-test main.cpp)
target_compile_features(romfs-test PRIVATE cxx_std_20)
target_link_libraries(romfs-test PRIVATE ${LIBROMFS_LIBRARY})
add_test(NAME romfs-text-test COMMAND romfs-test text)
add_test(NAME romfs-binary-test COMMAND romfs-test binary)
