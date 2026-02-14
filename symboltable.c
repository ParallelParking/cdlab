#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LEN 128
#define TABLE_SIZE 10

const char* datatypes[] = {
    "char",
    "double",
    "float",
    "int",
    "long",
    "short"
};
#define NUM_DATATYPES 6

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
#define NUM_KEYWORDS 32

const char* builtin[] = {
    "printf",
    "scanf"
};
#define NUM_BUILTIN 2

static int row = 1;
static int col = 1;

typedef struct token {
    char lexeme[MAX_LEN];
    char type[MAX_LEN];
    int row;
    int col;
} token;

typedef struct symbol {
    char lexeme[MAX_LEN];
    char category[MAX_LEN];
    char datatype[MAX_LEN];
    int size;
    int index;
    struct symbol* next;
} *symbolPtr;

symbolPtr table[TABLE_SIZE];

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

int isDataType(token tok) {
    if (!isKeyword(tok.lexeme)) return 0;
    for (int i = 0; i < NUM_DATATYPES; i++) {
        if (strcmp(tok.lexeme, datatypes[i]) == 0) return 1;
    }
    return 0;
}

int isBuiltin(char* identifier) {
    for (int i = 0; i < NUM_BUILTIN; i++) {
        if (strcmp(identifier, builtin[i]) == 0) return 1;
    }
    return 0;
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

int hasher(char* s) {
    int sum = 0;
    for (int i = 0; s[i]; i++) sum += s[i];
    return sum % TABLE_SIZE;
}

void insertSymbol(char* lexeme, char* category, char* datatype, int size) {
    int bucket = hasher(lexeme);
    symbolPtr trav = table[bucket];
    while (trav) {
        if (strcmp(trav->lexeme, lexeme) == 0) return;
        trav = trav->next;
    }
    
    symbolPtr symbol = (symbolPtr) malloc(sizeof(struct symbol));
    symbol->index = hasher(lexeme);
    strcpy(symbol->lexeme, lexeme);
    strcpy(symbol->category, category);
    strcpy(symbol->datatype, datatype);
    symbol->size = size;
    symbol->next = table[bucket];
    table[bucket] = symbol;

}

void printSymbolTable() {
    printf("SYMBOL TABLE\nBUCKET\tLEXEME\tCATEGORY\tDATATYPE\tSIZE\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        symbolPtr trav = table[i];
        while (trav) {
            printf("%d\t%-10s\t%-10s\t%-10s\t%d\n",
                    trav->index,
                    trav->lexeme,
                    trav->category,
                    trav->datatype,
                    trav->size);
            trav = trav->next;
        }
    }
}

int main(int argc, char* argv[]) {
    FILE* file = fopen(argv[1], "r");
    token tok;

    char type[MAX_LEN] = ""; // stores type for all possible identifiers
    char identifier[MAX_LEN]; // stores identifier for all candidate functions
    int candidate_func = 0; // flag for possible function-identifier

    while ((tok = getNextToken(file)).row != -1) {
        displayToken(tok);

        if (isDataType(tok)) strcpy(type, tok.lexeme);

        if (candidate_func == 1) {
            candidate_func = 0;
            if (strcmp(tok.lexeme, "(") == 0) {
                if (isBuiltin(identifier)) {
                    insertSymbol(identifier, "BUILTIN", type, 0);
                } else {
                    insertSymbol(identifier, "FUNC", type, 0);
                }
            } else {
                insertSymbol(identifier, "VAR", type, 4);
            }
            
        }

        if (strcmp(tok.type, "IDENTIFIER") == 0 && candidate_func == 0) {
            candidate_func = 1;
            strcpy(identifier, tok.lexeme);
        }
    }
    printSymbolTable();
}