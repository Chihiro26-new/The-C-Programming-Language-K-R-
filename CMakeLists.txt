cmake_minimum_required(VERSION 3.10)
project(MyProject C CXX)

# 指定 C/C++ 标准
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# 查找 src 下所有 .c 和 .cpp 文件
file(GLOB_RECURSE SOURCES
    "src/*.c"
    "src/*.cpp"
)

# 创建可执行文件
add_executable(Mytest ${SOURCES})

# 为目标设置头文件搜索路径（clangd 识别、干净写法）
target_include_directories(Mytest
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include
)
