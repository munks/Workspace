#include <stdio.h>
#include <ctype.h>

#define STATE_NONE  0
#define STATE_TYPE  1
#define STATE_VAR   2
#define STATE_

int wmain (int argc, wchar_t* argv[]) {
    FILE *fp = _wfopen(argv[1], "r+");
    if (!fp) return 1;

    char token[128];
    int ti = 0;
    int c;
    int state;

    while ((c = fgetc(fp)) != EOF) {
        if (isalnum(c) || c == '_') {
            token[ti++] = c;
        } else {
            if (ti > 0) {
                token[ti] = '\0';
                printf("TOKEN: %s\n", token);
                ti = 0;
            }

            printf("SEP: %c\n", c);
        }
    }

    fclose(fp);
    return 0;
}