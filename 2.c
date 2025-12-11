#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <math.h>

#ifndef PART
#define PART 3 
#endif

uint64_t part_one(FILE *file) {
    uint64_t sum = 0;

    uint64_t current;
    uint64_t second;

    // each range
    while (fscanf(file, "%lu-%lu", &current, &second) == 2) {
        fseek(file, 1, SEEK_CUR);
        
        uint64_t div = 10;
        uint64_t length = 1;
        while (current <= second) {
            // determine how long the number is
            while (current / div > 0) {
                div *= 10;
                length++;
            }
            
            // skip numbers with an odd length
            if (length % 2 == 1) {
                current = div;
                continue;
            }
            
            int half_div = pow(10, length / 2);
            if (current / half_div == current % half_div) {
                sum += current;
            }

            current++;
        }
    }

    return sum;
}

uint64_t part_two(FILE *file) {
    uint64_t sum = 0;

    uint64_t current;
    uint64_t second;

    // each range
    while (fscanf(file, "%lu-%lu", &current, &second) == 2) {
        fseek(file, 1, SEEK_CUR);
        
        uint64_t div = 10;
        uint64_t length = 1;
        while (current <= second) {
            // determine how long the number is
            while (current / div > 0) {
                div *= 10;
                length++;
            }
            
            for (int pattern_len = 1; pattern_len <= length / 2; pattern_len ++) {
                if (length % pattern_len != 0) continue;

                uint64_t test_current = current;
                uint64_t pattern_div = pow(10, pattern_len);
                for (int i = 1; i < length / pattern_len; i++) {
                    if ((test_current / pattern_div) % pattern_div != test_current % pattern_div) goto end;

                    test_current /= pattern_div;
                }

                sum += current;
                break;
                end:
            }

            current++;
        }
    }

    return sum;
}

int main() {
    FILE *file = fopen("inputs/2.txt", "r");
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