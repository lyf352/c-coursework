#include <stdio.h>

int main()
{
    int n, i, j;
    int a[10][10];
    int s1 = 0;
    int s2 = 0;

    printf("请输入 n（n<=10）：");
    if (scanf("%d", &n) != 1 || n < 1 || n > 10)
    {
        printf("输入错误：n 的范围是 1~10。\n");
        return 1;
    }

    printf("请输入 %d 个整数：\n", n * n);
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &a[i][j]);

    printf("\n矩阵形式：\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%5d", a[i][j]);
        printf("\n");
    }

    for (i = 0; i < n; i++)
    {
        s1 = s1 + a[i][i];
        s2 = s2 + a[i][n - 1 - i];
    }

    printf("\n主对角线元素之和 = %d\n", s1);
    printf("辅对角线元素之和 = %d\n", s2);

    return 0;
}
