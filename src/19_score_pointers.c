#include <stdio.h>

#define MAX_PLAYERS 50
#define JUDGE_COUNT 5
#define NAME_LEN 21

struct player
{
    char name[NAME_LEN];
    double score[JUDGE_COUNT];
    double final_score;
};

int input_players(struct player *p, int n)
{
    struct player *start;
    struct player *end;
    int j;

    start = p;
    end = p + n;
    while (p < end)
    {
        printf("\n请输入第%d位选手的姓名：", (int)(p - start) + 1);
        if (scanf("%20s", p->name) != 1)
        {
            return 0;
        }
        printf("请输入5位评委给%s的评分：", p->name);
        for (j = 0; j < JUDGE_COUNT; j++)
        {
            if (scanf("%lf", p->score + j) != 1)
            {
                return 0;
            }
        }
        p++;
    }
    return 1;
}

void output_scores(const struct player *p, int n)
{
    const struct player *end;
    int j;

    end = p + n;
    printf("\n已录入的评委评分：\n");
    printf("姓名        ");
    for (j = 0; j < JUDGE_COUNT; j++)
    {
        printf("   评委%d", j + 1);
    }
    printf("\n");

    while (p < end)
    {
        printf("%-12s", p->name);
        for (j = 0; j < JUDGE_COUNT; j++)
        {
            printf("%8.1f", *(p->score + j));
        }
        printf("\n");
        p++;
    }
}

void compute_final(struct player *p, int n)
{
    struct player *end;
    double sum;
    double max_score;
    double min_score;
    double *q;

    end = p + n;
    while (p < end)
    {
        sum = 0.0;
        max_score = *p->score;
        min_score = *p->score;
        q = p->score;
        while (q < p->score + JUDGE_COUNT)
        {
            sum += *q;
            if (*q > max_score)
            {
                max_score = *q;
            }
            if (*q < min_score)
            {
                min_score = *q;
            }
            q++;
        }
        p->final_score = (sum - max_score - min_score) / (JUDGE_COUNT - 2);
        p++;
    }
}

void output_report(const struct player *p, int n)
{
    const struct player *start;
    const struct player *end;
    int j;

    start = p;
    end = p + n;
    printf("\n============================== 比赛成绩单 ==============================\n");
    printf("序号 姓名       ");
    for (j = 0; j < JUDGE_COUNT; j++)
    {
        printf("   评委%d", j + 1);
    }
    printf("    最后得分\n");
    printf("------------------------------------------------------------------------\n");

    while (p < end)
    {
        printf("%-4d%-12s", (int)(p - start) + 1, p->name);
        for (j = 0; j < JUDGE_COUNT; j++)
        {
            printf("%8.1f", *(p->score + j));
        }
        printf("%12.2f\n", p->final_score);
        p++;
    }
    printf("========================================================================\n");
    printf("最后得分 =（5位评委总分 - 一个最高分 - 一个最低分）/ 3\n");
}

int main(void)
{
    struct player players[MAX_PLAYERS];
    int n;

    printf("请输入选手人数（1-%d）：", MAX_PLAYERS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_PLAYERS)
    {
        printf("选手人数不合法，程序结束。\n");
        return 1;
    }

    if (!input_players(players, n))
    {
        printf("\n输入不合法，程序结束。\n");
        return 1;
    }

    output_scores(players, n);
    compute_final(players, n);
    output_report(players, n);

    return 0;
}
