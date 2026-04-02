#include <stdio.h>
#include "os.h"

void Math_init(void) {
    printf("[OS] Math module loaded.\n");
}

int Math_add(int x, int y) {
    return x + y;
}

int Math_subtract(int x, int y) {
    return x - y;
}

int Math_multiply(int x, int y) {
    long long r = (long long)x * (long long)y;
    return (int)r;
}

int Math_divide(int x, int y) {
    if (y == 0) {
        Sys_error(1);
        return 0;
    }
    return x / y;
}

int Math_mod(int x, int y) {
    if (y == 0) {
        Sys_error(2);
        return 0;
    }
    return x % y;
}

int Math_power(int base, int exponent) {
    int result = 1;
    int i = 0;

    if (exponent < 0) {
        return 0;
    }

    for (i = 0; i < exponent; ++i) {
        result = Math_multiply(result, base);
    }

    return result;
}
