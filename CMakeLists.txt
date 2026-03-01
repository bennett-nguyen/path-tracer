cmake_minimum_required(VERSION 3.24)
project(RTX CXX C)

if (NOT (${CMAKE_SYSTEM_NAME} STREQUAL "Windows" OR ${CMAKE_SYSTEM_NAME} STREQUAL "Linux"))
    message(FATAL_ERROR "Unsupported platform.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ../bin)

set(BASE_SOURCE_FILES)
set(MATH_SOURCE_FILES)
set(MATERIAL_SOURCE_FILES)
set(TEXTURE_SOURCE_FILES)
set(MAIN_SOURCE_FILES src/main.cpp)

set(DEP_FILES external/stb_image.cpp)

file(GLOB BASE_SOURCE_FILES CONFIGURE_DEPENDS "src/base/*.cpp")
file(GLOB MATH_SOURCE_FILES CONFIGURE_DEPENDS "src/math/*.cpp")
file(GLOB MATERIAL_SOURCE_FILES CONFIGURE_DEPENDS "src/material/*.cpp")
file(GLOB TEXTURE_SOURCE_FILES CONFIGURE_DEPENDS "src/texture/*.cpp")

list (APPEND DEPS_FILES
    ${STB_SOURCE_FILE}
)

list (APPEND SOURCE_FILES
        ${BASE_SOURCE_FILES}
        ${MATH_SOURCE_FILES}
        ${MATERIAL_SOURCE_FILES}
        ${TEXTURE_SOURCE_FILES})

include_directories(${PROJECT_NAME}
    include/base
    include/material
    include/math
    include/texture
    include
    external
)

set(WARNING_FLAGS "-Wall -Wextra -Wconversion -Wsign-conversion -pedantic")
set(CMAKE_CXX_FLAGS_DEBUG "-g3 ${WARNING_FLAGS}")
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")

# Suppress all warnings, debugging information, and perform optimizations for dependency files
set_source_files_properties(${DEPS_FILES} PROPERTIES COMPILE_FLAGS "-w -g0 -O2 -DNDEBUG")

add_executable(${PROJECT_NAME} ${MAIN_SOURCE_FILES} ${SOURCE_FILES})

if ((${CMAKE_SYSTEM_NAME} STREQUAL "Linux"))
    target_link_libraries(${PROJECT_NAME})
endif()

#add_custom_command(
#        TARGET ${PROJECT_NAME} POST_BUILD
#        COMMAND bash -c "mkdir -pv ../bin/resources"
#        VERBATIM
#)
#
#add_custom_command(
#        TARGET ${PROJECT_NAME} POST_BUILD
#        COMMAND bash -c "cp -ruv ../src/resources ../bin"
#        VERBATIM
#)