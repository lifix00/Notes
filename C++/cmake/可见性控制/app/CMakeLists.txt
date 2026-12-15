add_executable(app main.cpp)

target_link_libraries(app
  PRIVATE util   # app 只是自己要用 util，app 没有公共头文件对外暴露，所以 PRIVATE
)