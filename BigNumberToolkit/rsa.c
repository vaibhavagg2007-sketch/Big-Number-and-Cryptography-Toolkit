#include "rsa.h"

// Classroom example only. All intermediate products fit in 32 bits.
unsigned rsa_power(unsigned value, unsigned exponent) {
    unsigned result = 1;
    value %= RSA_N;
    while (exponent) {
        if (exponent % 2) result = result * value % RSA_N;
        value = value * value % RSA_N;
        exponent /= 2;
    }
    return result;
}
