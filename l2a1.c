// ID all function definitions in the program

#include <stdio.h>
#include <string.h>

#define MAX_LEN 1024

int main(int argc, char* argv[]) {
    FILE* file = fopen(argv[1], "r");
    char buf[MAX_LEN];
    while (fgets(buf, MAX_LEN, file)) {
        char ret_type[MAX_LEN], fn_id[MAX_LEN], params[MAX_LEN];
        if (strchr(buf, '(') && strchr(buf, ')') && strchr(buf, '{')) {
            if (sscanf(buf, "%s %[^ (](%[^)])", ret_type, fn_id, params) == 3) {
                int num_params = 0;
                if (!(params == '\0' || strcmp(params, "void") == 0)) {
                    for (int i = 0; params[i] != '\0'; i++) {
                        if (params[i] == ',') num_params += 1;
                    }
                    num_params += 1;
                }
                printf("Function ID: %s\nReturn type: %s\nNum. Params: %d\n\n", fn_id, ret_type, num_params);
            }
        }
    }
    fclose(file);
    return 0;
}