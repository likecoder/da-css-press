find_package(GTest REQUIRED)
include_directories(${GTEST_INCLUDE_DIRS})

add_executable(css_minifier_test
    test_css_minifier.cpp
)

if(MSVC)
    target_compile_options(css_minifier_test PRIVATE /W4)
else()
    target_compile_options(css_minifier_test PRIVATE -Wall -Wextra -Wpedantic)
endif()

target_link_libraries(css_minifier_test
    ${GTEST_BOTH_LIBRARIES}
    css-press
)

add_test(NAME css_minifier_test COMMAND css_minifier_test)
