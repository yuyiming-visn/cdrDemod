add_executable(test_cdr main.c)


# 添加头文件
target_include_directories(test_cdr
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/../inlcude
        ${CMAKE_CURRENT_SOURCE_DIR}/../src
        ${CMAKE_CURRENT_SOURCE_DIR}/../../DRADecoder/include
) 

# 添加库所在目录绝对路径
find_library(DRA_LIBRARY
    NAMES libDRADecoder
    PATHS ${CMAKE_CURRENT_SOURCE_DIR}/../../DRADecoder/build
)

target_link_libraries(test_cdr
    PUBLIC
        CDRDemod::CDRDemod 
        ${DRA_LIBRARY}
)
