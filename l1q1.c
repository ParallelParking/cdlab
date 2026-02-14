// Print no. of lines and characters in file

#include <stdio.h>

int main(int argc, char* argv[]) {
    FILE* filepath = fopen(argv[1], "r");
    int c;
    int nc = 0;
    int nl = 0;
    int is_first_entry = 1; // handle empty file edge case
    while ((c = fgetc(filepath)) != EOF) {
        if (is_first_entry) {
            nl += 1;
            is_first_entry = 0;
        }
        if (c == '\n') nl += 1;
        nc += 1;
    }
    printf("Lines: %d\nCharacters: %d\n", nl, nc);
    fclose(filepath);
    return 0;
}