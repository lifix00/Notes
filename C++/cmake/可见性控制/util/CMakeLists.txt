add_library(util STATIC
  util.cpp
)

target_include_directories(util
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../core/include
)

target_link_libraries(util
  PUBLIC core # 因为 util.h 里 #include 了 core.h，core 是 util 公共接口的一部分
)