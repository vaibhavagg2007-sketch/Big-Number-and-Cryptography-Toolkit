#include "prime.h"

uint32_t smallest_factor(uint32_t n) {
    if (n < 2 || n % 2 == 0) return n < 2 ? 0 : 2;
    for (uint32_t d = 3; d <= n / d; d += 2)
        if (n % d == 0) return d;
    return n;
}
