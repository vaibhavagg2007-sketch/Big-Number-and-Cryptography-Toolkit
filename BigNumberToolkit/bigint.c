#include "bigint.h"
#include <string.h>

// Store the units digit first so carry moves toward higher indices.
static BigInt zero(void) {
    BigInt z = {{0}, 1, 1};
    return z;
}

static void trim(BigInt *x) {
    while (x->length > 1 && !x->digit[x->length-1]) x->length--;
    if (x->length == 1 && !x->digit[0]) x->sign = 1;
}

int big_parse(const char *s, BigInt *out) {
    BigInt x = zero();
    if (*s == '-' || *s == '+') x.sign = *s++ == '-' ? -1 : 1;
    size_t len = strlen(s);
    if (!len || len > MAX_DIGITS) return 0;
    x.length = (int)len;
    for (int i = 0; i < x.length; i++) {
        if (s[i] < '0' || s[i] > '9') return 0;
        x.digit[x.length-1-i] = s[i] - '0';
    }
    trim(&x);
    *out = x;
    return 1;
}

void big_format(const BigInt *n, char *out) {
    if (n->sign < 0) *out++ = '-';
    for (int i = n->length-1; i >= 0; i--) *out++ = '0' + n->digit[i];
    *out = 0;
}

static int compare(const BigInt *a, const BigInt *b) {
    if (a->length != b->length) return a->length - b->length;
    for (int i = a->length-1; i >= 0; i--)
        if (a->digit[i] != b->digit[i]) return a->digit[i] - b->digit[i];
    return 0;
}

// Subtract magnitudes in place when |a| >= |b|.
static void reduce(BigInt *a, const BigInt *b) {
    int borrow = 0;
    for (int i = 0; i < a->length; i++) {
        int d = a->digit[i] - borrow - (i < b->length ? b->digit[i] : 0);
        borrow = d < 0;
        a->digit[i] = d + 10 * borrow;
    }
    trim(a);
}

BigInt big_add(BigInt a, BigInt b) {
    if (a.sign != b.sign) {
        if (compare(&a, &b) < 0) { reduce(&b, &a); return b; }
        reduce(&a, &b);
        return a;
    }
    BigInt x = zero();
    x.sign = a.sign;
    x.length = a.length > b.length ? a.length : b.length;
    int carry = 0;
    for (int i = 0; i < x.length; i++) {
        int d = carry + (i < a.length ? a.digit[i] : 0)
                      + (i < b.length ? b.digit[i] : 0);
        x.digit[i] = d % 10;
        carry = d / 10;
    }
    if (carry) x.digit[x.length++] = carry;
    trim(&x);
    return x;
}

BigInt big_sub(BigInt a, BigInt b) {
    b.sign *= -1;
    return big_add(a, b);
}

BigInt big_mul(BigInt a, BigInt b) {
    BigInt x = zero();
    x.sign = a.sign * b.sign;
    x.length = a.length + b.length;
    for (int i = 0; i < a.length; i++) {
        int carry = 0;
        for (int j = 0; j < b.length; j++) {
            int d = x.digit[i+j] + a.digit[i] * b.digit[j] + carry;
            x.digit[i+j] = d % 10;
            carry = d / 10;
        }
        x.digit[i+b.length] = carry;
    }
    trim(&x);
    return x;
}

int big_div(BigInt a, BigInt b, BigInt *q, BigInt *r) {
    if (b.length == 1 && !b.digit[0]) return 0;
    *q = *r = zero();
    q->length = a.length;
    for (int i = a.length-1; i >= 0; i--) {
        // Bring down one digit. Each quotient digit needs at most 9 subtractions.
        memmove(r->digit+1, r->digit, r->length);
        r->length++;
        r->digit[0] = a.digit[i];
        trim(r);
        while (compare(r, &b) >= 0) {
            reduce(r, &b);
            q->digit[i]++;
        }
    }
    q->sign = a.sign * b.sign;
    r->sign = a.sign;
    trim(q);
    trim(r);
    return 1;
}
