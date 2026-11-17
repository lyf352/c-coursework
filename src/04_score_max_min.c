#include <stdio.h>

int main()
{
    int i, n;
    double score, max, min; 

    printf("请输入评委人数：\n");
    scanf("%d", &n);

    printf("请输入第1位评委的打分：\n");
    scanf("%lf", &max);
    min = max;

    for (i = 2; i <= n; i++)
    {
        printf("请输入第%d位评委的打分：\n", i);
        scanf("%lf", &score);

        if (score > max)
            max = score;
        if (score < min)
            min = score;
    }

    printf("该选手的最高分是：%lf\n", max);
    printf("该选手的最低分是：%lf\n", min);

    return 0;
}