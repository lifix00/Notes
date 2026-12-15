#include "util.h"

int util_add_then_square(int a, int b) {
    int sum = core_add(a, b);   // 用到 core
    return sum * sum;
}