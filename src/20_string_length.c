#include <stdio.h>

#define MAX_LENGTH 1024

int string_length(const char *s)
{
    const char *p;

    p = s;
    while (*p != '\0')
    {
        p++;
    }
    return (int)(p - s);
}

int main(void)
{
    char str[MAX_LENGTH];
    char *p;
    int length;

    printf("请输入一个字符串：");
    if (fgets(str, sizeof(str), stdin) == NULL)
    {
        printf("输入不合法，程序结束。\n");
        return 1;
    }

    p = str;
    while (*p != '\0')
    {
        p++;
    }
    while (p > str && (*(p - 1) == '\n' || *(p - 1) == '\r'))
    {
        p--;
        *p = '\0';
    }

    length = string_length(str);
    printf("字符串长度：%d\n", length);

    return 0;
}
