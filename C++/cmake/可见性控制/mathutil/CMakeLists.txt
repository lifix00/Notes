add_library(mathutil INTERFACE)   # 没有源文件，是接口库

target_include_directories(mathutil
  INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include   # 自己没东西编译，只把路径传给下游
)