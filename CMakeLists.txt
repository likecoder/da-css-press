cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(css-compressor VERSION 1.0)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 添加可执行文件
add_executable(css-compressor main.cpp css_compressor.cpp)

# 添加头文件目录
target_include_directories(css-compressor PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# 安装目标
install(TARGETS css-compressor DESTINATION bin)
install(FILES css_compressor.h DESTINATION include)

# 启用测试
enable_testing()

# 添加测试
add_test(NAME BasicTest COMMAND css-compressor ${CMAKE_CURRENT_SOURCE_DIR}/test.css)

# 设置测试属性
set_tests_properties(BasicTest PROPERTIES PASS_REGULAR_EXPRESSION "compressed successfully")
