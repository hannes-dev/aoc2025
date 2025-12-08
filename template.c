#include <stdio.h>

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

    printf("part one: %d\n", part_one(file));

    fseek(file, 0, SEEK_SET);
    printf("part two: %d\n", part_two(file));

    fclose(file);
}