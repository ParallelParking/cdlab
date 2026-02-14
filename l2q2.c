// Remove all preprocessor directives
// NOTE: fails to remove when there is leading whitespace on preproc dir lines

#include <stdio.h>

int main(int argc, char* argv[]) {
    FILE* src = fopen(argv[1], "r");
    FILE* dst = fopen(argv[2], "w");
    int c;
    int is_newline = 1;
    int is_preproc_dir = 0;
    while ((c = fgetc(src)) != EOF) {
        if (is_newline) {
            is_newline = 0;
            if (c == '#') is_preproc_dir = 1;
        }
        if (!is_preproc_dir) {
            fputc(c, dst);
        }
        if (c == '\n') {
            is_newline = 1;
            is_preproc_dir = 0;
        }
    }
    fclose(src);
    fclose(dst);
    return 0;
}