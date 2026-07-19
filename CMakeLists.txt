cmake_minimum_required(VERSION 3.20)
project(reinforcement_learning_mdp VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

add_library(mdp_core
    src/mdp.cpp
    src/mdp_parfait.cpp
    src/ProgDym.cpp
    src/mdp_parfait_exemple.cpp
)
target_include_directories(mdp_core PUBLIC include)

if(MSVC)
    target_compile_options(mdp_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(mdp_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Avoid accidental loading of an incompatible MinGW runtime from another tool
# distribution on Windows (for example Anaconda's older libstdc++).
if(MINGW)
    target_link_options(mdp_core PUBLIC -static-libgcc -static-libstdc++)
endif()

if(ENABLE_SANITIZERS AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang" AND NOT WIN32)
    target_compile_options(mdp_core PUBLIC -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(mdp_core PUBLIC -fsanitize=address,undefined)
endif()

add_executable(run src/main.cpp)
target_link_libraries(run PRIVATE mdp_core)

include(CTest)
if(BUILD_TESTING)
    file(GLOB TEST_FILES CONFIGURE_DEPENDS test/*.cpp)
    foreach(test_file IN LISTS TEST_FILES)
        get_filename_component(test_name "${test_file}" NAME_WE)
        add_executable(${test_name} "${test_file}")
        target_link_libraries(${test_name} PRIVATE mdp_core)
        add_test(NAME ${test_name} COMMAND ${test_name})
    endforeach()
endif()
