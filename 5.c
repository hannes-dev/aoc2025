#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#ifndef PART
#define PART 3 
#endif

uint64_t part_one(FILE* file) {
    uint64_t first;
    uint64_t second;

    uint64_t ranges[256][2];
    int range_i = 0;
    while (fscanf(file, "%lu-%lu", &first, &second) == 2) {
        // printf("%lu-%lu\n", first, second);
        ranges[range_i][0] = first;
        ranges[range_i][1] = second;
        range_i++;
    }
    
    uint64_t valid = 0;

    do {
        // printf("%lu\n", first);
        for (int i = 0; i < range_i; i++) {
            if (first >= ranges[i][0] && first <= ranges[i][1]) {
                valid++;
                break;
            }
        }
    } while (fscanf(file, "%lu", &first) == 1);

    return valid;
}

int comp(const void *a, const void *b) {
    const uint64_t *first = (const uint64_t *)a;
    const uint64_t *second = (const uint64_t *)b;

    return (first[0] > second[0]) - (first[0] < second[0]);
}

uint64_t part_two(FILE* file) {
    uint64_t first;
    uint64_t second;

    uint64_t ranges[256][2];
    int range_i = 0;
    while (fscanf(file, "%lu-%lu", &first, &second) == 2) {
        // printf("%lu-%lu\n", first, second);
        ranges[range_i][0] = first;
        ranges[range_i][1] = second;
        range_i++;
    }

    qsort(ranges, range_i, sizeof(ranges[0]), comp);

    uint64_t valid = 0;
    uint64_t last_end = 0;
    for (int i = 0; i < range_i; i++) {
        if (last_end >= ranges[i][0]) {
            if (last_end < ranges[i][1]) {
                valid += ranges[i][1] - last_end;
                last_end = ranges[i][1];
            }
        } else {
            valid += ranges[i][1] - ranges[i][0] + 1;
            last_end = ranges[i][1];
        }
    }

    return valid;
}

int main() {
    FILE *file = fopen("inputs/5.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "could not open file\n");
        exit(1);
    }
#if PART & 1
    printf("part one:\n%lu\n", part_one(file));
#endif

#if PART & 2
    fseek(file, 0, SEEK_SET);
    printf("part two:\n%lu\n", part_two(file));
#endif

    fclose(file);
}