add_library(core STATIC
  core.cpp
)

target_include_directories(core 
  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include # 下游要能 #include "core.h"
  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src    # 只有 core.cpp 要 #include "internal.h"
)