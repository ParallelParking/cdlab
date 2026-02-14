// Reverse file and store in dest. file, also display size of file

#include <stdio.h>

int main(int argc, char* argv[]) {
    FILE* src = fopen(argv[1], "r");
    FILE* dst = fopen(argv[2], "w");
    long src_start = ftell(src);
    fseek(src, -1, SEEK_END);
    int size = ftell(src) + 1;
    printf("Size of file: %d\n", size);
    while (ftell(src) != src_start) {
        int c = fgetc(src);
        fputc(c, dst);
        fseek(src, -2, SEEK_CUR);
    }
    int c = fgetc(src); // capture src_start
    fputc(c, dst);
    fclose(src);
    fclose(dst);
    return 0;
}