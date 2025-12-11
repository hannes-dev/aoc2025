#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#ifndef PART
#define PART 3 
#endif

int part_one(FILE* file) {
    char line[256];
    line[0] = '.';

    char *warehouse[139];
    warehouse[0] = "...........................................................................................................................................";

    int buf_i = 1; // start at 1 to skip
    while (fgets(line + 1, 255, file)) {
        int nl = strcspn(line, "\n\0");
        line[nl] = '.';
        line[nl + 1] = '\0';
        
        warehouse[buf_i] = malloc(140);
        strcpy(warehouse[buf_i], line);
        buf_i++;
    }

    warehouse[buf_i] = "...........................................................................................................................................";

    int len = strlen(warehouse[1]);
    int accesible = 0;
    for (int l = 1; l < buf_i; l++) {
        for (int c = 0; c < len; c++) {
            if (warehouse[l][c] != '@') continue;
            int neighbours = (warehouse[l-1][c-1] == '@') +
                             (warehouse[l-1][c] == '@') +
                             (warehouse[l-1][c+1] == '@') +
                             (warehouse[l][c-1] == '@') +
                             (warehouse[l][c+1] == '@') +
                             (warehouse[l+1][c-1] == '@') +
                             (warehouse[l+1][c] == '@') +
                             (warehouse[l+1][c+1] == '@');

            if (neighbours < 4) {
                accesible++;
            }
        }
    }
    
    return accesible;
}

int remove_rolls(char **warehouse, int rows) {
    int accesible = 0;
    for (int l = 1; l < rows; l++) {
        for (int c = 0; c < strlen(warehouse[1]); c++) {
            if (warehouse[l][c] != '@') continue;
            int neighbours = (warehouse[l-1][c-1] == '@') +
                             (warehouse[l-1][c] == '@') +
                             (warehouse[l-1][c+1] == '@') +
                             (warehouse[l][c-1] == '@') +
                             (warehouse[l][c+1] == '@') +
                             (warehouse[l+1][c-1] == '@') +
                             (warehouse[l+1][c] == '@') +
                             (warehouse[l+1][c+1] == '@');

            if (neighbours < 4) {
                warehouse[l][c] = '.';
                accesible++;
            }
        }
    }

    return accesible;
}

int part_two(FILE* file) {
    char line[256];
    line[0] = '.';

    char *warehouse[139];
    warehouse[0] = "...........................................................................................................................................";

    int buf_i = 1; // start at 1 to skip first line
    while (fgets(line + 1, 255, file)) {
        int nl = strcspn(line, "\n\0");
        line[nl] = '.';
        line[nl + 1] = '\0';
        
        warehouse[buf_i] = malloc(140);
        strcpy(warehouse[buf_i], line);
        buf_i++;
    }

    warehouse[buf_i] = "...........................................................................................................................................";

    int accesible = 0;
    int removed = 0;
    do {
        removed = remove_rolls(warehouse, buf_i);
        accesible += removed;
    } while (removed > 0);

    return accesible;
}

int main() {
    FILE *file = fopen("inputs/4.txt", "r");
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