// full-caps all C keywords

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define BUF_LEN 64
#define NUM_KEYWORDS 32

const char* keywords[] = {
    "auto", 
    "break", 
    "case", 
    "char", 
    "continue", 
    "do", 
    "default", 
    "const", 
    "double", 
    "else", 
    "enum", 
    "extern", 
    "for", 
    "if", 
    "goto", 
    "float", 
    "int", 
    "long", 
    "register", 
    "return", 
    "signed", 
    "static", 
    "sizeof", 
    "short", 
    "struct", 
    "switch", 
    "typedef", 
    "union", 
    "void", 
    "while", 
    "volatile", 
    "unsigned"
};

int main(int argc, char* argv[]) {
    FILE* src = fopen(argv[1], "r");
    FILE* dst = fopen(argv[2], "w");
    int c = fgetc(src);
    char buf[BUF_LEN] = "\0";
    int buf_ptr = 0;
    int eof_reached = 0;
    do {
        if (isalpha(c)) {
            buf[buf_ptr++] = c;
        } else {
            if (buf_ptr != 0) {
                buf[buf_ptr] = '\0';
                for (int i = 0; i < NUM_KEYWORDS; i++) {
                    if (strcmp(buf, keywords[i]) == 0) {
                        for (int j = 0; j < buf_ptr; j++) {
                            buf[j] ^= 32;
                        }
                        break;
                    }
                }
                for (int i = 0; i < buf_ptr; i++) {
                    fputc(buf[i], dst);
                }
                buf_ptr = 0;
                buf[buf_ptr] = '\0';
            }
            if (!eof_reached) fputc(c, dst);
        }
        if (eof_reached) break;
        c = fgetc(src);
        if (c == EOF) eof_reached = 1;
    } while (1);
    fclose(src);
    fclose(dst);
    return 0;
}