add_executable(test_dra main.c)
# add_executable(test_dra test_ts.c)
# add_executable(test_dra test_ResetWaveFileSize.c)

# 添加头文件
target_include_directories(test_dra
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/../inlcude
) 

# 添加库所在目录绝对路径
# find_library(xxx_LIBRARY
#     NAMES libxxx
#     PATHS ${CMAKE_CURRENT_SOURCE_DIR}/../../libs/xxx
# )

target_link_libraries(test_dra
    PUBLIC
        DRADecoder::DRADecoder 
      # ${xxx_LIBRARY}
)
