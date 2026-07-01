#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

#define BLOCK_SIZE 256
#define HIGH_ENTROPY 7.0

double calc_entropy(uint8_t *data, size_t len) {
    size_t freq[256] = {0};
    for (size_t i = 0; i < len; i++) freq[data[i]]++;
    double e = 0.0;
    for (int i = 0; i < 256; i++) {
        if (freq[i] == 0) continue;
        double p = (double)freq[i] / len;
        e -= p * log2(p);
    }
    return e;
}

void print_block(uint8_t *data, size_t len, size_t offset) {
    printf("0x%06zX ", offset);
    for (size_t i = 0; i < len && i < 16; i++) {
        printf("%02X ", data[i]);
    }
    printf("... ");
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "rb");
    if (!f) {
        perror("fopen");
        return 1;
    }

    fseek(f, 0, SEEK_END);
    size_t size = ftell(f);
    fseek(f, 0, SEEK_SET);

    uint8_t *buf = malloc(size);
    fread(buf, 1, size, f);
    fclose(f);

    printf("file size: %zu bytes\n", size);
    printf("block size: %d bytes\n", BLOCK_SIZE);
    printf("high entropy threshold: %.1f\n\n", HIGH_ENTROPY);

    size_t blocks = (size + BLOCK_SIZE - 1) / BLOCK_SIZE;
    for (size_t b = 0; b < blocks; b++) {
        size_t off = b * BLOCK_SIZE;
        size_t len = (off + BLOCK_SIZE > size) ? (size - off) : BLOCK_SIZE;
        double e = calc_entropy(buf + off, len);
        print_block(buf + off, len, off);
        printf("entropy: %.4f %s\n", e, e > HIGH_ENTROPY ? "[HIGH]" : "");
    }

    free(buf);
    return 0;
}
