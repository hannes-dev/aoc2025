#include <stdio.h>
#include <stdlib.h>

#ifndef PART
#define PART 3 
#endif

int part_one(FILE* file) {
    char buf[256];

    int dial = 50;
    int zero_count = 0;

    while (fgets(buf, sizeof(buf), file)) {
        int nr = atoi(buf + 1);
        if (buf[0] == 'L') nr = -nr;
        dial = (dial + nr) % 100;

        if (dial < 0) {
            dial = 100 + dial;
        }

        if (dial == 0) {
            zero_count++;
        }
    }

    return zero_count;
}

int part_two(FILE *file) {
    int dial = 50;
    int clicks = 0;

    char direction;
    int delta;
    while (fscanf(file, "%c%d", &direction, &delta) == 2) {
        if (direction == 'L') delta = -delta;

        int new_dial = dial + delta;
        if (dial > 0 && new_dial <= 0) clicks++;

        clicks += abs(new_dial / 100);
        new_dial %= 100;

        if (new_dial < 0) {
            new_dial += 100;
        }

        dial = new_dial;
    }

    return clicks;
}

int main() {
    FILE *file = fopen("inputs/1.txt", "r");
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

