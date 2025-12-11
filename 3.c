#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <inttypes.h>

#ifndef PART
#define PART 3 
#endif

int part_one(FILE* file) {
    char buf[256];

    int sum = 0;

    while (fgets(buf, sizeof(buf), file)) {
        int len = strlen(buf) - 1;
        buf[len] = '\0';

        int largest_i = 0;
        for (int i = 0; i < len - 1; i++) {
            if (buf[i] > buf[largest_i]) largest_i = i;
        }

        int scn_largest_i = largest_i + 1;
        for (int i = scn_largest_i; i < len; i++) {
            if (buf[i] > buf[scn_largest_i]) scn_largest_i = i;
        }

        char number[] = {buf[largest_i], buf[scn_largest_i], '\0'};
        sum += atoi(number);
    }

    return sum;
}

uint64_t part_two(FILE* file) {
    char buf[256];

    uint64_t sum = 0;

    while (fgets(buf, sizeof(buf), file)) {
        char number[13];
        number[12] = '\0';

        // remove the newline if it exists
        buf[strcspn(buf, "\n")] = '\0';
        int len = strlen(buf);
        
        int largest_i = 0;
        for (int i = 0; i < 12; i++) {
            // check all number starting from the current one
            // but leave enough numbers
            for (int buf_i = largest_i; buf_i < len - 11 + i; buf_i++) {
                if (buf[buf_i] > buf[largest_i]) largest_i = buf_i;
            }

            number[i] = buf[largest_i];
            largest_i++; // start from the next one
        }
        
        sum += atol(number);
    }

    return sum;
}

int main() {
    FILE *file = fopen("inputs/3.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "could not open file\n");
        exit(1);
    }
#if PART & 1
    printf("part one:\n%d\n", part_one(file));
#endif

#if PART & 2
    fseek(file, 0, SEEK_SET);
    printf("part two:\n%d\n", part_two(file));
#endif

    fclose(file);
}