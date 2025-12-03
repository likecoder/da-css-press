cmake_minimum_required(VERSION 3.10)
project(css-press VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(include)

add_executable(css-press
    src/main.cpp
    src/css_minifier.cpp
)

if(MSVC)
    target_compile_options(css-press PRIVATE /W4 /WX)
else()
    target_compile_options(css-press PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

install(TARGETS css-press DESTINATION bin)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()