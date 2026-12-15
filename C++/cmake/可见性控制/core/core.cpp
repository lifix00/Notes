#include "core.h"
#include "internal.h"   // 只有 core 自己需要

int core_internal_helper(int x) { return x * 2; }

int core_add(int a, int b) { return a + b; }