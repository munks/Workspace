#include <stdio.h>
#include <wchar.h>

int main () {
    wchar_t *a = L"ABCDEFG";

    printf("%d\n", (int)(wcschr(a, L'D') - a));
    return 0;
}