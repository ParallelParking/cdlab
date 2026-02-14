// display no. of blank lines, blank spaces and lines ending in semicolon

#include <stdio.h>

int main(int argc, char* argv[]) {
    FILE* file = fopen(argv[1], "r");
    int c = fgetc(file);
    int blank_lines = 0;
    int blank_spaces = 0;
    int semicolon_lines = 0;
    if (c == '\n') blank_lines += 1; // handle 1st line blank
    if (c == ' ') blank_spaces += 1; // handle first character space
    int p;
    while (1) {
        p = c;
        c = fgetc(file);
        if (p == '\n' && (c == '\n' || c == EOF)) blank_lines += 1;
        if (c == ' ') blank_spaces += 1;
        if (p == ';' && (c == '\n' || c == EOF)) semicolon_lines += 1;
        if (c == EOF) break;
    }
    printf("Blank lines: %d\nBlank spaces: %d\nSemicolon lines: %d\n", blank_lines, blank_spaces, semicolon_lines);
    fclose(file);
    return 0;
}