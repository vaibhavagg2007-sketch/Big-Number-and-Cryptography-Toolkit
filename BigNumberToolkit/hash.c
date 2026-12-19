#include "hash.h"
#include <stdio.h>

int file_hash(const char *path, uint64_t *hash) {
    FILE *file = fopen(path, "rb");
    if (!file) return 0;
    uint64_t h = 14695981039346656037ULL;
    unsigned char buffer[4096];
    size_t count;
    while ((count = fread(buffer, 1, sizeof buffer, file)) > 0)
        for (size_t i = 0; i < count; i++) {
            h ^= buffer[i];
            h *= 1099511628211ULL;
        }
    int ok = !ferror(file);
    fclose(file);
    *hash = h;
    return ok;
}
