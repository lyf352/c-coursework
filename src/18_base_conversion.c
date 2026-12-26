#include <stdio.h>

void convert(unsigned long n, int base);
void print_result(unsigned long magnitude, int base, int negative);

void convert(unsigned long n, int base)
{
    static const char digit[] = "0123456789ABCDEF";

    if (n >= (unsigned long)base)
    {
        convert(n / base, base);
    }
    putchar(digit[n % base]);
}

void print_result(unsigned long magnitude, int base, int negative)
{
    if (negative)
    {
        putchar('-');
    }
    convert(magnitude, base);
    putchar('\n');
}

int main(void)
{
    long n;
    unsigned long magnitude;
    int negative;

    negative = 0;
    printf("请输入一个十进制整数：");
    if (scanf("%ld", &n) != 1)
    {
        printf("输入不合法，程序结束。\n");
        return 1;
    }

    if (n < 0)
    {
        negative = 1;
        magnitude = (unsigned long)(-(n + 1)) + 1UL;
    }
    else
    {
        magnitude = (unsigned long)n;
    }

    printf("十进制：%ld\n", n);
    printf("二进制：");
    print_result(magnitude, 2, negative);
    printf("八进制：");
    print_result(magnitude, 8, negative);
    printf("十六进制：");
    print_result(magnitude, 16, negative);

    return 0;
}
