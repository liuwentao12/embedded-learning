#include <stdio.h>
#include <stdarg.h>

int sum(int count, ...)
{
    va_list args;

    va_start(args,count);

    int total = 0;
    for (int i = 0; i < count; i++)
    {
        int value = va_arg(args,int);
        total += value;
    }

    va_end(args);
     
    return total;
}

int main(void)
{
    int result = sum(3,10,23,55,65);
    printf("result = %d \n",result);

    float f = 3.14f;
    printf("%f\n", f);

    return 0;
}
