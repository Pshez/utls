cmake_minimum_required(VERSION 3.6)
project(ca_common_base CXX)

include(${CMAKE_BINARY_DIR}/conanbuildinfo.cmake)
conan_basic_setup()

# при линковке тестов не находятся символы из библиотек spdlog и fmt
if(CMAKE_TESTING_ENABLED)
    set(GTEST_LIBRARY ${CONAN_LIBS_GTEST} ${CONAN_LIBS_SPDLOG} ${CONAN_LIBS_FMT})
endif()

add_subdirectory("utils")
