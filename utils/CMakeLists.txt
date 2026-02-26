cmake_minimum_required(VERSION 3.6)

project(utils_root)

# policies
cmake_policy(SET CMP0015 NEW) # relative paths in link_directories

if(NOT DEFINED CMAKE_PREFIX_PATH)
    message(FATAL_ERROR
            "CMAKE_PREFIX_PATH value isn't forwarded to CMake")
endif()

if(NOT DEFINED COMPONENT_NAME)
    set(COMPONENT_NAME "utils" CACHE STRING "Component name, used for localizaion")
endif()

set(CMAKE_VERBOSE_MAKEFILE           TRUE)
set(CMAKE_EXPORT_COMPILE_COMMANDS    ON) # Write compile_commands.json


set(CMAKE_CXX_STANDARD               17)
set(CMAKE_CXX_STANDARD_REQUIRED      ON)
set(CMAKE_CXX_EXTENSIONS             OFF)
set(CMAKE_CXX_VISIBILITY_PRESET      hidden)
set(CMAKE_VISIBILITY_INLINES_HIDDEN  ON)
set(CMAKE_C_FLAGS   "${CMAKE_C_FLAGS}   -std=c99 -Wall -Wextra -fPIC")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -fPIC")

include_directories(
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_PREFIX_PATH}/include
)

if(DEFINED ADDITIONAL_INCLUDE_DIRECTORY)
    include_directories(${ADDITIONAL_INCLUDE_DIRECTORY})
endif()

link_directories(
        ${CMAKE_PREFIX_PATH}/lib
)

if(DEFINED ADDITIONAL_LINK_DIRECTORY)
    link_directories(${ADDITIONAL_LINK_DIRECTORY})
endif()

set(LIBRARY_OUTPUT_PATH   ${CMAKE_PREFIX_PATH}/lib)
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_PREFIX_PATH}/bin)
set(CMAKE_INSTALL_RPATH "\$ORIGIN/../lib")

add_definitions(-DCOMPONENT_NAME="${COMPONENT_NAME}")
add_compile_definitions(FMT_HEADER_ONLY)

find_package(nlohmann_json REQUIRED)
find_package(Threads REQUIRED)

file(GLOB_RECURSE UTILS_SRC CONFIGURE_DEPENDS implementation/src/*.cpp implementation/src/*.c)

add_library(utils ${UTILS_SRC})

target_include_directories(utils PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(utils PUBLIC
        ${CONAN_LIBS_SPDLOG}
        ${CONAN_LIBS_FMT}
        ${CONAN_LIBS_NLOHMANN_JSON})

install(TARGETS utils
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib)

install(DIRECTORY interfaces/ DESTINATION include/ca_service/utils/interfaces)
install(FILES implementation/config.h DESTINATION include/ca_service/utils)

#option(CMAKE_TESTING_ENABLED "Build Utils tests" OFF)

if(CMAKE_TESTING_ENABLED)
    enable_testing()
    add_subdirectory(tests)
endif()