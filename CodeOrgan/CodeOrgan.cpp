#include <stdio.h>

char crlf[1] = {'\n'};
char tab[1] = {'\t'};

int wmain (int argc, wchar_t* argv[]) {
    FILE *f, *of;
    char c[2];
    wchar_t path2[32767];
    int brac = 0;

    if (argc != 2) { return 1; }

    f = _wfopen(argv[1], L"r+");
    swprintf(path2, L"%ls%ls", argv[1], L"_output");
    of = _wfopen(path2, L"w+");

    if (!f) { return 1; }
    if (!of) { return 1; }

    while (true) {
        fread(c, sizeof(char), 2, f);
        if (ferror(f)) { break; }
        
        switch (c[0]) {
            case '{':
                brac++;
                break;
            case '}':
                brac--;
                fwrite(crlf, sizeof(char), 1, of);
                for (int i = 0; i < brac; i++) {
                    fwrite(tab, sizeof(char), 1, of);
                }
                break;
        }
        fwrite(c, sizeof(char), 1, of);
        switch (c[0]) {
            case ';':
            case '{':
            case '}':
                if (c[0] == '}' && (c[1] == ';' || c[1] == ',')) { break; }
                fwrite(crlf, sizeof(char), 1, of);
                for (int i = 0; i < brac; i++) {
                    fwrite(tab, sizeof(char), 1, of);
                }
                break;
        }
        if (feof(f)) { break; }
        fseek(f, -1, SEEK_CUR);
    }

    fclose(f);
    fclose(of);

    return 0;
}