
#include <stdio.h>

int main()
{
    int n;
    int a, b, c;
    int count;

    count = 0;
    printf("所有的水仙花数：\n");

    for (n = 100; n <= 999; n++)
    {
        a = n / 100;             
        b = n / 10 % 10;         
        c = n % 10;              

        if (a * a * a + b * b * b + c * c * c == n)
        {
            printf("%d = %d^3 + %d^3 + %d^3\n", n, a, b, c);
            count = count + 1;
        }
    }

    printf("\n水仙花数共有 %d 个。\n", count);

    return 0;
}