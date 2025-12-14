add_executable(test_cdr main.c)


# 添加头文件
target_include_directories(test_cdr
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/../CDRDemod/include
        ${CMAKE_CURRENT_SOURCE_DIR}/../DRADecoder/include
) 

if(WIN32)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -m32")
    message(STATUS "Building on Windows: x86")
elseif(UNIX)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -m64")
    message(STATUS "Building on Linux: x86_64")
endif()

target_link_libraries(test_cdr
    PUBLIC
        cdrRelease::cdrRelease
)
