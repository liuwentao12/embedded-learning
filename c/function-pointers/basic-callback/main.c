#include <stdio.h>

typedef int (*Func)(int, int);

int add(int a, int b)
{
    return a + b;
}

int sub(int a, int b)
{
    return a - b;
}

void test_func(Func t)
{
    printf("%d\n", t(1, 2));
}

int main(void)
{
    Func p = add;
    Func q = sub;
    test_func(p);
    test_func(q);
    return 0;
}