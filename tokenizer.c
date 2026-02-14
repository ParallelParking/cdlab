#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 128

static int row = 1;
static int col = 1;

typedef struct token {
    char lexeme[MAX_LEN];
    char type[MAX_LEN];
    int row;
    int col;
} token;

// Wrapper for fgetc to correctly update row and col always.
int nextChar(FILE* file) {
    int c = fgetc(file);

    if (c == EOF) return EOF;

    if (c == '\n') {
        row += 1;
        col = 1;
    } else {
        col += 1;
    }

    return c;
}

// wrapper alternative to ungetc / fseek(file, -1, SEEK_CUR) use-cases maintaining row and col
void pushbackChar(int c, FILE* file) {
    if (c == EOF) return;

    ungetc(c, file);

    if (c == '\n') {
        row -= 1;
        col = 1; // no way to know prev. col len.
    } else {
        col -= 1;
    }
}

const char *keywords[] = {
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
#define NUM_KEYWORDS 32

int isKeyword(char* lexeme) {
    for (int i = 0; i < NUM_KEYWORDS; i++) {
        if (strcmp(lexeme, keywords[i]) == 0) return 1;
    }
    return 0;
}

int isOperatorChar(int c) {
    return strchr("+-*/%=<>!&|", c) != NULL;
}

int isSpecialSymbol(int c) {
    return strchr(";,(){}[]", c) != NULL;
}

void displayToken(token tok) {
    char out[MAX_LEN];
    if (strcmp(tok.type, "KEYWORD") == 0 ||
        strcmp(tok.type, "SPECIAL_SYMBOL") == 0 ||
        strcmp(tok.type, "OPERATOR") == 0) {
            strcpy(out, tok.lexeme);
    } else {
        strcpy(out, tok.type);
    }
    printf("< %s , %d , %d >\n", out, tok.row, tok.col);
}

token getNextToken(FILE* file) {
    token tok;
    tok.row = -1;
    
    int c;

    while ((c = nextChar(file)) != EOF) {

        // ignore whitespace
        if (isspace(c)) continue;

        // ignore preprocessor directives
        if (c == '#') {
            while ((c = nextChar(file)) != EOF && c != '\n');
            continue;
        }

        // ignore comments
        if (c == '/') {
            c = nextChar(file);
            if (c == '/') {
                while ((c = nextChar(file)) != EOF && c != '\n');
                continue;
            } else if (c == '*') {
                while ((c = nextChar(file)) != EOF) {
                    if (c == '*') {
                        c = nextChar(file);
                        if (c == '/') break;
                        else pushbackChar(c, file);
                    }
                }
                continue;
            } else {
                pushbackChar(c, file);
            }
        }

        // finalise token row and col
        tok.row = row;
        tok.col = col - 1; // nextChar increments col before this assignment, so this correct that

        // identify string literal tokens
        if (c == '\"') {
            int l = 0;
            tok.lexeme[l++] = '\"';
            while ((c = nextChar(file)) != EOF && c != '\"') tok.lexeme[l++] = c;
            tok.lexeme[l++] = '\"';
            tok.lexeme[l] = '\0';
            strcpy(tok.type, "STRING_LITERAL");
            return tok;
        }

        // identify character constant tokens
        if (c == '\'') {
            int l = 0;
            tok.lexeme[l++] = '\'';
            while ((c = nextChar(file)) != EOF && c != '\'') tok.lexeme[l++] = c;
            tok.lexeme[l++] = '\'';
            tok.lexeme[l] = '\0';
            strcpy(tok.type, "CHARACTER_CONSTANT");
            return tok;
        }

        // classify between keywords and identifiers
        if (isalpha(c) || c == '_') {
            int l = 0;
            tok.lexeme[l++] = c;
            while ((c = nextChar(file)) != EOF && (isalnum(c) || c =='_')) tok.lexeme[l++] = c;
            tok.lexeme[l] = '\0';
            pushbackChar(c, file); // unreads last (non-token) character
            if (isKeyword(tok.lexeme)) strcpy(tok.type, "KEYWORD");
            else strcpy(tok.type, "IDENTIFIER");
            return tok;
        }

        // identify numeric constant tokens
        if (isdigit(c)) {
            int l = 0;
            tok.lexeme[l++] = c;
            while ((c = nextChar(file)) != EOF && isdigit(c)) tok.lexeme[l++] = c;
            tok.lexeme[l] = '\0';
            pushbackChar(c, file); // unreads last (non-token) character
            strcpy(tok.type, "NUMERIC_CONSTANT");
            return tok;
        }

        // identify operator tokens
        if (isOperatorChar(c)) {
            int l = 0;
            tok.lexeme[l++] = c;
            int d = nextChar(file);
            if ((c=='=' && d=='=') ||
                (c=='!' && d=='=') ||
                (c=='<' && d=='=') ||
                (c=='>' && d=='=') ||
                (c=='+' && d=='+') ||
                (c=='-' && d=='-') ||
                (c=='&' && d=='&') ||
                (c=='|' && d=='|') ||
                (c=='+' && d=='=') ||
                (c=='-' && d=='=') ||
                (c=='*' && d=='=') ||
                (c=='/' && d=='=') ||
                (c=='%' && d=='=')) {
                    tok.lexeme[l++] = d;
            } else {
                pushbackChar(d, file);
            }
            tok.lexeme[l] = '\0';
            strcpy(tok.type, "OPERATOR");
            return tok;
        }

        // identify special symbol
        if (isSpecialSymbol(c)) {
            tok.lexeme[0] = c;
            tok.lexeme[1] = '\0';
            strcpy(tok.type, "SPECIAL_SYMBOL");
            return tok;
        }
    }
    return tok;
}

int main(int argc, char* argv[]) {
    FILE* file = fopen(argv[1], "r");
    token tok;

    while ((tok = getNextToken(file)).row != -1) {
        displayToken(tok);
    }
}