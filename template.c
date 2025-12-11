#include <stdio.h>

#ifndef PART
#define PART 3 
#endif

int part_one(FILE* file) {
    return 0;
}

int part_two(FILE* file) {
    return 0;
}

int main() {
    FILE *file = fopen("inputs/.txt", "r");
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