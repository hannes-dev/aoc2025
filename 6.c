#include <stdio.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#ifndef PART
#define PART 3 
#endif

int part_one(FILE* file) {
    char buf[4096];

    uint16_t numbers[4][1024];
    int line_i = 0;
    int nms_i = 0;
    int nr_amt = 0;

    uint64_t total = 0;

    while (fgets(buf, 4096, file)) {
        char number[16];
        int num_i = 0;
        for (int i = 0; i < strlen(buf); i++) {
            if (buf[i] == ' ' && num_i > 0) {
                number[num_i] = '\0';
                numbers[line_i][nms_i] = atoi(number);
                nms_i++;
                num_i = 0;
            } else {
                number[num_i] = buf[i];
                num_i++;
            }
        }

        nr_amt = nms_i;
        line_i++;
    }
    return 0;
}

int part_two(FILE* file) {
    return 0;
}

int main() {
    FILE *file = fopen("inputs/6.txt", "r");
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