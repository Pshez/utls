cmake_minimum_required(VERSION 3.6)

project(utils_tests)

file(GLOB SRC *.cpp)

include_directories(..)

add_executable(${PROJECT_NAME} ${SRC})

target_link_libraries(${PROJECT_NAME} gtest utils ${CONAN_LIBS_POCO} ${CONAN_LIBS_PCRE2} ${CONAN_LIBS_ZLIB})

add_test(NAME ${PROJECT_NAME} COMMAND ${PROJECT_NAME})
