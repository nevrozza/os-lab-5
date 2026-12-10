cmake_minimum_required(VERSION 3.16)
project(os_lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(WIN32)
    set(LOADER src/loader/windows.cpp)
    set(CMAKE_SHARED_LIBRARY_PREFIX "")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(LOADER src/loader/linux.cpp)
    set(CMAKE_BUILD_RPATH_USE_ORIGIN ON)
else()
    message(FATAL_ERROR "Supported platforms: Linux and Windows")
endif()

foreach(number 1 2)
    add_library(implementation${number} SHARED src/libraries/library${number}.cpp)
    target_compile_definitions(implementation${number} PRIVATE LAB_EXPORT)
endforeach()

add_executable(program1 src/program1.cpp src/commands/commands.cpp)
target_compile_definitions(program1 PRIVATE LAB_IMPORT)
target_link_libraries(program1 PRIVATE implementation1)

add_executable(program2 src/program2.cpp src/commands/commands.cpp ${LOADER})
target_link_libraries(program2 PRIVATE ${CMAKE_DL_LIBS})
add_dependencies(program2 implementation1 implementation2)

include(CTest)
if(BUILD_TESTING)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    add_test(NAME lab5 COMMAND "${Python3_EXECUTABLE}"
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_lab5.py"
        "$<TARGET_FILE:program1>" "$<TARGET_FILE:program2>"
        "$<TARGET_FILE:implementation1>" 1)
endif()
