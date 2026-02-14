// replace all blank spaces and tabs with a single space

#include <stdio.h>

int is_whitespace(int c) {
    if (c == '\t' || c == ' ') return 1;
    return 0;
}

int main(int argc, char* argv[]) {
    FILE* src = fopen(argv[1], "r");
    FILE* dst = fopen(argv[2], "w");
    int c;
    int in_whitespace = 0;
    while ((c = fgetc(src)) != EOF) {
        if (is_whitespace(c)) {
            if (!in_whitespace) fputc(' ', dst);
            in_whitespace = 1;
        } else {
            in_whitespace = 0;
            fputc(c, dst);
        }
    }
    fclose(src);
    fclose(dst);
    return 0;
}