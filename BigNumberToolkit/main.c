#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <ctype.h>
#include "bigint.h"
#include "prime.h"
#include "rsa.h"
#include "hash.h"

static char line[4096];

static void ask(const char *prompt) {
    for (;;) {
        printf("%s", prompt);
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) exit(0);
        if (strchr(line, '\n') || feof(stdin)) {
            line[strcspn(line, "\r\n")] = 0;
            return;
        }
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
        puts("Input too long. Try again.");
    }
}

static unsigned number(const char *prompt, unsigned limit) {
    for (;;) {
        ask(prompt);
        if (*line && strspn(line, "0123456789") == strlen(line)) {
            unsigned long long x = strtoull(line, NULL, 10);
            if (x <= limit) return (unsigned)x;
        }
        printf("Enter a whole number from 0 to %u.\n", limit);
    }
}

static BigInt read_big(const char *prompt) {
    BigInt x;
    do {
        ask(prompt);
        if (big_parse(line, &x)) return x;
        puts("Enter a signed integer with 1 to 1000 digits.");
    } while (1);
}

static void show(const char *label, BigInt x) {
    char result[CAPACITY+2];
    big_format(&x, result);
    printf("  %-12s %s\n", label, result);
}

static void arithmetic(void) {
    puts("\nBIG INTEGER ARITHMETIC  |  Up to 1000 digits each");
    BigInt a = read_big("A > ");
    BigInt b = read_big("B > ");
    BigInt q, r;
    show("A + B", big_add(a,b));
    show("A - B", big_sub(a,b));
    show("A * B", big_mul(a,b));
    if (big_div(a,b,&q,&r)) {
        show("A / B", q);
        show("Remainder", r);
    } else puts("  Cannot divide by zero.");
}

static void prime(void) {
    unsigned n = number("Test an integer (0 to 4294967295) > ", UINT32_MAX);
    unsigned d = smallest_factor(n);
    if (!d) puts("Neither prime nor composite.");
    else if (d == n) printf("%u is prime.\n", n);
    else printf("%u is composite. %u x %u = %u\n", n, d, n/d, n);
}

static void demo(void) {
    puts("\nTEXTBOOK RSA  |  Educational example only");
    puts("p = 61, q = 53, n = 3233, phi = 3120");
    puts("Public (e,n) = (17,3233)    Private (d,n) = (2753,3233)");
    unsigned m = number("Message number (0 to 3232, try 65) > ", RSA_N-1);
    unsigned c = rsa_power(m, RSA_E);
    unsigned recovered = rsa_power(c, RSA_D);
    printf("Encrypted  = %u^17 mod 3233 = %u\n", m, c);
    printf("Decrypted  = %u^2753 mod 3233 = %u\n", c, recovered);
    puts(m == recovered ? "PASS - Original message recovered." : "FAIL");
}

static void integrity(void) {
    puts("\nFNV-1a 64-bit  |  Checks accidental changes only");
    ask("File path (try sample.txt) > ");
    char *path = line;
    size_t len = strlen(line);
    if (len >= 2 && line[0] == '"' && line[len-1] == '"') {
        line[len-1] = 0;
        path++;
    }
    uint64_t h;
    if (!file_hash(path, &h)) { puts("Cannot read file. Check the path."); return; }
    printf("Hash = %016" PRIx64 "\n", h);
    ask("Previous hash (Enter to skip) > ");
    if (!*line) return;
    if (strlen(line) != 16 || strspn(line,"0123456789abcdefABCDEF") != 16)
        puts("Invalid hash. Expected 16 hexadecimal digits.");
    else puts(h == strtoull(line,NULL,16) ? "MATCH - Same checksum." :
                                             "MISMATCH - Different checksum.");
}

int main(void) {
    puts("================================================");
    puts("       BIG NUMBER AND CRYPTOGRAPHY TOOLKIT");
    puts("          Vaibhav  |  HD.SC.U4CSE25023");
    puts("================================================");
    for (;;) {
        puts("\n  1  Big integer arithmetic    2  Prime test");
        puts("  3  RSA demonstration         4  File integrity");
        puts("  0  Exit");
        switch (number("\nSelect > ",4)) {
            case 1: arithmetic(); break;
            case 2: prime(); break;
            case 3: demo(); break;
            case 4: integrity(); break;
            case 0: return 0;
        }
    }
}
