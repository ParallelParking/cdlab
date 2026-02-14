// merge lines from 2 files alternately into a third file

#include <stdio.h>

int line_writer(FILE* src, FILE* dst) {
    int c = fgetc(src);
    while (c != EOF && c != '\n') {
        fputc(c, dst);
        c = fgetc(src);
    }
    if (c != EOF) {
        fputc(c, dst);
        return 0;
    } else {
        return 1; // indicates src has EOFed
    }
}

int main(int argc, char* argv[]) {
    FILE* src1 = fopen(argv[1], "r");
    FILE* src2 = fopen(argv[2], "r");
    FILE* dst = fopen(argv[3], "w");
    int flip = 0;
    int end1 = 0;
    int end2 = 0;
    while (1) {
        if (!flip) {
            end1 = line_writer(src1, dst);
            if (!end2) flip = 1;
        } else {
            end2 = line_writer(src2, dst);
            if (!end1) flip = 0;
        }
        if (end1 && end2) break;
    }
    fclose(src1);
    fclose(src2);
    fclose(dst);
    return 0;
}