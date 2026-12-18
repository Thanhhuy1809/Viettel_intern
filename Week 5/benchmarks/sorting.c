#include <stdint.h>
#include <stdio.h>
#include <stddef.h>

#define ARRAY_SIZE 16384

static uint32_t data[ARRAY_SIZE];
static uint32_t temp[ARRAY_SIZE];

int main(void)
{
    uint32_t state = 123456789u;

    for (size_t i = 0; i < ARRAY_SIZE; i++) {
        state = state * 1664525u + 1013904223u;
        data[i] = state;
    }

    uint32_t *src = data;
    uint32_t *dst = temp;

    for (size_t width = 1; width < ARRAY_SIZE; width *= 2) {

        for (size_t left = 0; left < ARRAY_SIZE;
             left += 2 * width) {

            size_t mid = left + width;
            size_t right = left + 2 * width;

            if (mid > ARRAY_SIZE)
                mid = ARRAY_SIZE;

            if (right > ARRAY_SIZE)
                right = ARRAY_SIZE;

            size_t i = left;
            size_t j = mid;
            size_t k = left;

            while (i < mid && j < right) {
                if (src[i] <= src[j])
                    dst[k++] = src[i++];
                else
                    dst[k++] = src[j++];
            }

            while (i < mid)
                dst[k++] = src[i++];

            while (j < right)
                dst[k++] = src[j++];
        }

        uint32_t *swap = src;
        src = dst;
        dst = swap;
    }

    if (src != data) {
        for (size_t i = 0; i < ARRAY_SIZE; i++)
            data[i] = src[i];
    }

    int sorted = 1;
    uint64_t checksum = 0;

    for (size_t i = 0; i < ARRAY_SIZE; i++) {

        if (i > 0 && data[i - 1] > data[i])
            sorted = 0;

        checksum += (uint64_t)data[i] * (i + 1);
    }

    printf("Benchmark: Merge Sort\n");
    printf("Array size: %d\n", ARRAY_SIZE);
    printf("Sorted correctly: %s\n", sorted ? "YES" : "NO");
    printf("Checksum: %llu\n", (unsigned long long)checksum);

    return sorted ? 0 : 1;
}
