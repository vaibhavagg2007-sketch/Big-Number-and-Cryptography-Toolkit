#ifndef BIGINT_H
#define BIGINT_H

#define MAX_DIGITS 1000
#define CAPACITY (2 * MAX_DIGITS + 1)

typedef struct {
    unsigned char digit[CAPACITY];
    int length;
    int sign;
} BigInt;

int big_parse(const char *s, BigInt *out);
void big_format(const BigInt *n, char *out);
BigInt big_add(BigInt a, BigInt b);
BigInt big_sub(BigInt a, BigInt b);
BigInt big_mul(BigInt a, BigInt b);
int big_div(BigInt a, BigInt b, BigInt *q, BigInt *r);

#endif
