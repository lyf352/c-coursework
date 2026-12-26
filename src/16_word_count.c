#include <stdio.h>

int main()
{
    char line[200];
    int i;
    int count;
    int inword;

    printf("请输入一行字符：\n");
    if (fgets(line, sizeof(line), stdin) == NULL)
    {
        return 0;
    }

    count = 0;
    inword = 0;
    for (i = 0; line[i] != '\0'; i++)
    {
        if (line[i] == ' ' || line[i] == '\t' || line[i] == '\n')
        {
            inword = 0;
        }
        else if (inword == 0)
        {
            inword = 1;
            count++;
        }
    }

    printf("共有 %d 个单词。\n", count);

    return 0;
}
