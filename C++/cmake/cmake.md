两类目标：可执行文件、库
在这两类目标的生成过程中，需要经历编译和链接阶段。

target_include_directories: 作用于编译阶段，相当于给编译器 `-I` ，加入头文件的搜索路径，解决的是 `#include "xxx.h"` 找不到头文件的问题，
target_link_libraries：作用于链接阶段，给链接器提供库文件和符号，解决undefined symbol的问题。同时会把被依赖 target 的 INTERFACE 属性（包括 PUBLIC/INTERFACE 的 include 路径、编译定义、编译选项等）一并传播过来，所以不用再写target_include_directories。

使用上面的命令时可以使用三个关键字控制可见性，和依赖的传递。每个目标都有两个视角的考虑：一个是编译它，另一个是链接它。有些内部的头文件路径执行完编译时可见不让下游知道，有些纯头文件库或者聚合库没有`.cpp`（编译单元）可编译，但是下游需要知道它 `include` 的路径，有些核心库的头文件既在自身编译时需要知道对应路径，下游依赖这个库的也需要知道对应路径。

- `PUBLIC`: 目标编译时用，下游也用（依赖出现在了它的公共接口里）
- `PRIVATE`: 目标编译时用，不暴露给下游
- `INTERF` : 目标编译时不用，下游需要（纯转发库）

cmake -S . -B build-mutation -DCMAKE_BUILD_TYPE=Debug 这里的-DCMAKE_BUILD_TYPE=Debug有什么用处?

1. 编译器开启调试信息
2. 关闭优化

- `Debug`：带调试信息，低优化，适合 gdb/lldb 调试
- `Release`：高优化，去掉调试信息，定义 `NDEBUG`，assert 失效，速度快
- `RelWithDebInfo`：高优化 + 保留调试信息（兼顾性能和事后抓栈）
- `MinSizeRel`：以体积最小为目标的优化版本

