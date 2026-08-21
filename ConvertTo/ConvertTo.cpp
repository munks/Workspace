#include <stdio.h>
#include <windows.h>
#include <locale.h>

int main () {
    unsigned char str[256];
    wchar_t str2[256];
    int max, len = 0;

    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    while (true) {
        printf("\nInput: ");
        fgets((char*)str, sizeof(str), stdin);

        max = strlen((char*)str);
        str[max-- - 1] = '\0';

        puts("Output");
        printf("*UTF-8: ");
        for (int i = 0; i < max; i++) {
            if ((str[i] >> 6) != 0b10) {
                printf(" 0x");
            }
            printf("%X", str[i]);

        }

        puts("");

        MultiByteToWideChar(CP_UTF8, 0, (char*)str, -1, str2, 256);
        
        max = wcslen(str2);
        printf("*UTF-16: ");
        for (int i = 0; i < max; i++) {
            printf("0X%02X%02X ", ((unsigned char*)str2)[i * 2 + 1], ((unsigned char*)str2)[i * 2]);
        }
        puts("");
    }
    return 0;
}