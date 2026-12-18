#include <stdint.h>
#include <stdio.h>
#include <stddef.h>

#define DATA_SIZE (1024 * 1024)
#define ROUNDS 5

static uint8_t data[DATA_SIZE];

int main(void)
{
    for (size_t i = 0; i < DATA_SIZE; i++) {
        data[i] = (uint8_t)((i * 29u + 17u) & 0xffu);
    }

    for (uint32_t round = 0; round < ROUNDS; round++) {

        uint32_t state = 0x12345678u ^
                         (round * 0x9e3779b9u);

        for (size_t i = 0; i < DATA_SIZE; i++) {

            state ^= state << 13;
            state ^= state >> 17;
            state ^= state << 5;

            data[i] ^= (uint8_t)(state >> 24);
        }
    }

    uint64_t checksum = 14695981039346656037ULL;

    for (size_t i = 0; i < DATA_SIZE; i++) {
        checksum ^= data[i];
        checksum *= 1099511628211ULL;
    }

    printf("Benchmark: XOR Encryption\n");
    printf("Data size: %u bytes\n", DATA_SIZE);
    printf("Rounds: %d\n", ROUNDS);
    printf("Checksum: %llu\n",
           (unsigned long long)checksum);

    return 0;
}
