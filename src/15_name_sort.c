#include <stdio.h>
#include <string.h>

#define N 10
#define LEN 20

void sort_names(char name[][LEN], int n);

int main(void)
{
    char name[N][LEN];
    int i;

    printf("请输入10名选手的姓名（拼音或英文，每个长度小于20）：\n");
    for (i = 0; i < N; i++)
    {
        printf("第%d位选手：", i + 1);
        scanf("%19s", name[i]);
    }

    sort_names(name, N);

    printf("\n按字母顺序排列后的结果：\n");
    for (i = 0; i < N; i++)
    {
        printf("%2d. %s\n", i + 1, name[i]);
    }

    return 0;
}

void sort_names(char name[][LEN], int n)
{
    int i, j;
    char temp[LEN];

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1 - i; j++)
        {
            if (strcmp(name[j], name[j + 1]) > 0)
            {
                strcpy(temp, name[j]);
                strcpy(name[j], name[j + 1]);
                strcpy(name[j + 1], temp);
            }
        }
    }
}
