#include <stdio.h>
#include <string.h>

int main(void)
{
    char arr[] = "hello";
    char *p = "12345678";

    printf("sizeof(arr) = %zu\n", sizeof(arr));
    printf("strlen(arr) = %zu\n", strlen(arr));

    printf("sizeof(p) = %zu\n", sizeof(p));
    printf("strlen(p) = %zu\n", strlen(p));

    return 0;
}