#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LEX 64
#define FILEINPUT "l2q1.c"
#define TABLE_SIZE 10

typedef struct {
    char lexeme[MAX_LEX];
    char type[30];
    int row, col;
} token;

typedef struct sym {
    char lexeme[MAX_LEX];
    char category[10];
    char datatype[10];
    int size;
    int hashIndex;
    struct sym *next;
} *sym;

static int row = 1, col = 1;
sym symtab[TABLE_SIZE];

const char *keywords[] = {
    "int","float","char","if","else","for","while",
    "return","void","switch","case","break","const"
};
#define KEYWORD_COUNT 13

const char *builtins[] = {
    "printf","scanf"
};
#define BUILTIN_COUNT 2


int isKeyword(char *s){
    for(int i=0;i<KEYWORD_COUNT;i++)
        if(!strcmp(s,keywords[i]))
            return 1;
    return 0;
}

int isDataType(char *s){
    return !strcmp(s,"int") ||
           !strcmp(s,"char") ||
           !strcmp(s,"float") ||
           !strcmp(s,"double");
}

int isBuiltin(char *s){
    for(int i=0;i<BUILTIN_COUNT;i++)
        if(!strcmp(s,builtins[i]))
            return 1;
    return 0;
}

int isOperatorChar(char c){
    return strchr("+-*/%=<>!&|",c)!=NULL;
}

int isSpecialSymbol(char c){
    return strchr(";,(){}[]",c)!=NULL;
}

int hash(char *s){
    int sum=0;
    for(int i=0;s[i];i++)
        sum+=s[i];
    return sum%TABLE_SIZE;
}

void insertSymbol(char *name,char *category,char *datatype,int size){

    int h=hash(name);
    sym temp=symtab[h];

    while(temp){
        if(!strcmp(temp->lexeme,name))
            return;
        temp=temp->next;
    }

    sym node=(sym)malloc(sizeof(struct sym));
    strcpy(node->lexeme,name);
    strcpy(node->category,category);
    strcpy(node->datatype,datatype);
    node->size=size;
    node->hashIndex=h;

    node->next=symtab[h];
    symtab[h]=node;
}

void printSymbolTable(){

    printf("\nSYMBOL TABLE\n");
    printf("HASH\tLEXEME\t\tCATEGORY\tTYPE\tSIZE\n");

    for(int i=0;i<TABLE_SIZE;i++){
        sym temp=symtab[i];
        while(temp){
            printf("%d\t%-10s\t%-8s\t%-6s\t%d\n",
                   temp->hashIndex,
                   temp->lexeme,
                   temp->category,
                   temp->datatype,
                   temp->size);
            temp=temp->next;
        }
    }
}

void identifyToken(token *t){

    if(isKeyword(t->lexeme))
        strcpy(t->type,"KEYWORD");
    else if(isdigit(t->lexeme[0]))
        strcpy(t->type,"NUMERICAL_CONSTANT");
    else if(isalpha(t->lexeme[0])||t->lexeme[0]=='_')
        strcpy(t->type,"IDENTIFIER");
    else if(isOperatorChar(t->lexeme[0]))
        strcpy(t->type,"OPERATOR");
    else
        strcpy(t->type,"SPECIAL_SYMBOL");
}

const char *displayName(token *t){

    if(!strcmp(t->type,"KEYWORD"))return t->lexeme;
    if(!strcmp(t->type,"IDENTIFIER"))return "id";
    if(!strcmp(t->type,"NUMERICAL_CONSTANT"))return "num";
    if(!strcmp(t->type,"OPERATOR"))return t->lexeme;
    if(!strcmp(t->type,"SPECIAL_SYMBOL"))return t->lexeme;
    if(!strcmp(t->type,"STRING_LITERAL"))return "STRING_LITERAL";

    return t->type;
}


token getNextToken(FILE *fp){

    token t;
    t.row=-1;
    int c;

    while((c=fgetc(fp))!=EOF){

        if(isspace(c)){
            if(c=='\n'){row++;col=1;}
            else col++;
            continue;
        }

        if(c=='#'){
            while((c=fgetc(fp))!=EOF && c!='\n');
            row++;col=1;
            continue;
        }

        if(c=='/'){
            int d=fgetc(fp);
            if(d=='/'){
                while((c=fgetc(fp))!=EOF && c!='\n');
                row++;col=1;
                continue;
            }
            else if(d=='*'){
                while((c=fgetc(fp))!=EOF){
                    if(c=='*' && fgetc(fp)=='/')break;
                    if(c=='\n')row++;
                }
                col=1;
                continue;
            }
            else fseek(fp,-1,SEEK_CUR);
        }

        t.row=row;
        t.col=col;

        if(c=='"'){
            int k=0;
            t.lexeme[k++]='"';
            col++;
            while((c=fgetc(fp))!=EOF && c!='"'){
                t.lexeme[k++]=c;
                col++;
            }
            t.lexeme[k++]='"';
            t.lexeme[k]='\0';
            col++;
            strcpy(t.type,"STRING_LITERAL");
            return t;
        }

        if(isalpha(c)||c=='_'){
            int k=0;
            t.lexeme[k++]=c;col++;
            while((c=fgetc(fp))!=EOF && (isalnum(c)||c=='_')){
                t.lexeme[k++]=c;col++;
            }
            t.lexeme[k]='\0';
            fseek(fp,-1,SEEK_CUR);
            identifyToken(&t);
            return t;
        }

        if(isdigit(c)){
            int k=0;
            t.lexeme[k++]=c;col++;
            while((c=fgetc(fp))!=EOF && isdigit(c)){
                t.lexeme[k++]=c;col++;
            }
            t.lexeme[k]='\0';
            fseek(fp,-1,SEEK_CUR);
            strcpy(t.type,"NUMERICAL_CONSTANT");
            return t;
        }

        /* FULL DOUBLE OPERATOR HANDLING */
        if(isOperatorChar(c)){

            int d;
            int k=0;

            t.lexeme[k++]=c;
            col++;

            d=fgetc(fp);

            if(d!=EOF){

                if((c=='=' && d=='=') ||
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
                   (c=='%' && d=='=')){

                    t.lexeme[k++]=d;
                    col++;
                }
                else{
                    fseek(fp,-1,SEEK_CUR);
                }
            }

            t.lexeme[k]='\0';
            strcpy(t.type,"OPERATOR");
            return t;
        }

        if(isSpecialSymbol(c)){
            t.lexeme[0]=c;
            t.lexeme[1]='\0';
            col++;
            strcpy(t.type,"SPECIAL_SYMBOL");
            return t;
        }

        col++;
    }

    return t;
}


int main(){

    FILE *fp=fopen(FILEINPUT,"r");
    if(!fp){
        printf("Cannot open file\n");
        return 0;
    }

    token t;
    char lastType[10]="0";

    while((t=getNextToken(fp)).row!=-1){

        printf("< %s, %d, %d >\n",displayName(&t),t.row,t.col);

        if(!strcmp(t.type,"KEYWORD") && isDataType(t.lexeme))
            strcpy(lastType,t.lexeme);

        if(!strcmp(t.type,"IDENTIFIER")){

            int next=fgetc(fp);

            if(next=='('){
                if(isBuiltin(t.lexeme))
                    insertSymbol(t.lexeme,"BFUNC","0",0);
                else
                    insertSymbol(t.lexeme,"FUNC",lastType,0);
            }
            else{
                insertSymbol(t.lexeme,"VAR",lastType,4);
            }

            fseek(fp,-1,SEEK_CUR);
        }
    }

    fclose(fp);
    printSymbolTable();
    return 0;
}