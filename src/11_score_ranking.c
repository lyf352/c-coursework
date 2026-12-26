/* 实验六 第1题
 * 输入 10 位选手的最后得分，按分数由高到低排序后输出得分和名次。
 *
 * 做法：
 *   1. 两个平行数组存选手号与得分，排序时一起换，输出时才能对上是哪位选手
 *   2. 冒泡排序，从高到低；同分时按选手号先后，保证结果稳定可复现
 *   3. 名次按"并列占位"规则：1,1,3 —— 同分同名次，后面的名次跳过被占的位置
 *   4. 输入校验：必须是 0~100 的数字，输错让人重输，不往下跑
 */

#include <stdio.h>

#define N 10

int main(void)
{
    double score[N];
    int    id[N];
    int    i, j, rank;

    printf("请输入 %d 位选手的最后得分（0~100，空格或回车分隔）：\n", N);

    for (i = 0; i < N; i++)
    {
        int ok = 0;

        printf("第 %2d 位选手：", i + 1);
        fflush(stdout);

        /* 读一个数；读不到或超出范围就重输，不把脏数据带进排序 */
        while (!ok)
        {
            if (scanf("%lf", &score[i]) == 1 && score[i] >= 0.0 && score[i] <= 100.0)
            {
                ok = 1;
                break;
            }

            /* 输入流已结束（比如重定向的文件读完了），不能再等，直接退出 */
            if (feof(stdin))
            {
                printf("\n输入提前结束，只收到 %d 位选手的得分，程序退出。\n", i);
                return 1;
            }

            printf("  输入无效，请重新输入 0~100 的分数：");
            fflush(stdout);

            {
                int c;
                while ((c = getchar()) != '\n' && c != EOF)   /* 清掉这一行剩下的字符 */
                    ;
                if (c == EOF)
                {
                    printf("\n输入提前结束，只收到 %d 位选手的得分，程序退出。\n", i);
                    return 1;
                }
            }
        }

        id[i] = i + 1;
    }

    /* 冒泡排序：从高到低 */
    for (i = 0; i < N - 1; i++)
    {
        for (j = 0; j < N - 1 - i; j++)
        {
            if (score[j] < score[j + 1])          /* 后面的分更高，就换到前面 */
            {
                double ts = score[j];
                int    ti = id[j];
                score[j] = score[j + 1];
                id[j]    = id[j + 1];
                score[j + 1] = ts;
                id[j + 1]    = ti;
            }
        }
    }

    printf("\n--------------------------------\n");
    printf(" 名次   选手号    得分\n");
    printf("--------------------------------\n");

    rank = 1;
    for (i = 0; i < N; i++)
    {
        /* 和上一个分数不同，名次就跳到当前位置（并列占位） */
        if (i > 0 && score[i] < score[i - 1])
            rank = i + 1;

        printf(" %3d   第 %2d 位   %6.2f\n", rank, id[i], score[i]);
    }
    printf("--------------------------------\n");

    return 0;
}
