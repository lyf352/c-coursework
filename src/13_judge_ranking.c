#include <stdio.h>

#define MAXP 20
#define MAXJ 20

int main()
{
    int m, n;
    double a[MAXP][MAXJ];
    double avg[MAXP];
    double maxv[MAXP], minv[MAXP];
    int id[MAXP];
    int i, j, k, rank;
    double sum, t;

    printf("请输入选手人数和评委人数：");
    if (scanf("%d%d", &m, &n) != 2 || m < 1 || m > MAXP || n < 3 || n > MAXJ)
    {
        printf("输入错误：选手 1~20 人，评委 3~20 人。\n");
        return 1;
    }

    for (i = 0; i < m; i++)
    {
        printf("请输入第 %d 位选手的 %d 个分数：\n", i + 1, n);
        for (j = 0; j < n; j++)
        {
            printf("第 %d 位评委打分：", j + 1);
            while (scanf("%lf", &a[i][j]) != 1 || a[i][j] < 0 || a[i][j] > 100)
            {
                printf("输入错误，分数必须在 0~100 之间，请重新输入：");
                while (getchar() != '\n');

            }
        }
    }

    for (i = 0; i < m; i++)
    {
        sum = 0;
        maxv[i] = minv[i] = a[i][0];
        for (j = 0; j < n; j++)
        {
            sum = sum + a[i][j];
            if (a[i][j] > maxv[i]) maxv[i] = a[i][j];
            if (a[i][j] < minv[i]) minv[i] = a[i][j];
        }
        avg[i] = (sum - maxv[i] - minv[i]) / (n - 2);
        id[i] = i + 1;
    }

    for (i = 0; i < m - 1; i++)
    {
        for (j = 0; j < m - 1 - i; j++)
        {
            if (avg[j] < avg[j + 1])
            {
                t = avg[j];   avg[j] = avg[j + 1];   avg[j + 1] = t;
                t = maxv[j];  maxv[j] = maxv[j + 1]; maxv[j + 1] = t;
                t = minv[j];  minv[j] = minv[j + 1]; minv[j + 1] = t;
                k = id[j];    id[j] = id[j + 1];     id[j + 1] = k;
            }
        }
    }

    printf("\n名次   选手号   最后得分\n");
    rank = 1;
    for (i = 0; i < m; i++)
    {
        if (i > 0 && avg[i] < avg[i - 1])
            rank = i + 1;
        printf("%3d    %4d     %6.2f\n", rank, id[i], avg[i]);
    }

    return 0;
}
