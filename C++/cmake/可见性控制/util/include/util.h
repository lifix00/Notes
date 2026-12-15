#pragma once
#include "core.h"   // 注意：util 的公共头文件里 include 了 core.h

// 返回 core_add 结果的平方，接口里用到了 core 的函数
int util_add_then_square(int a, int b);