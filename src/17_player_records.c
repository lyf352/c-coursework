#include <stdio.h>
#include <math.h>

#define MAX_PLAYERS 10
#define MAX_JUDGES 10
#define NAME_LEN 21
#define EPS 1e-9

struct player
{
    char name[NAME_LEN];
    double score[MAX_JUDGES];
    double max_score;
    double min_score;
    double average;
    int rank;
};

int read_players(struct player s[], int n, int m)
{
    int i, j;

    for (i = 0; i < n; i++)
    {
        printf("\n请输入第%d位选手的姓名：", i + 1);
        if (scanf("%20s", s[i].name) != 1)
        {
            return 0;
        }
        printf("请输入%d位评委给%s的分数：", m, s[i].name);
        for (j = 0; j < m; j++)
        {
            if (scanf("%lf", &s[i].score[j]) != 1)
            {
                return 0;
            }
        }
    }
    return 1;
}

void compute_score(struct player *p, int m)
{
    int j;
    double sum;

    sum = 0.0;
    p->max_score = p->score[0];
    p->min_score = p->score[0];
    for (j = 0; j < m; j++)
    {
        sum += p->score[j];
        if (p->score[j] > p->max_score)
        {
            p->max_score = p->score[j];
        }
        if (p->score[j] < p->min_score)
        {
            p->min_score = p->score[j];
        }
    }
    p->average = (sum - p->max_score - p->min_score) / (m - 2);
}

void sort_players(struct player s[], int n)
{
    int i, j;
    struct player temp;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1 - i; j++)
        {
            if (s[j].average < s[j + 1].average)
            {
                temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }

    s[0].rank = 1;
    for (i = 1; i < n; i++)
    {
        if (fabs(s[i].average - s[i - 1].average) < EPS)
        {
            s[i].rank = s[i - 1].rank;
        }
        else
        {
            s[i].rank = i + 1;
        }
    }
}

void print_players(struct player s[], int n, int m)
{
    int i, j;
    char title[20];

    printf("\n==================== 选手得分及名次 ====================\n");
    printf("%4s  %-12s", "名次", "姓名");
    for (j = 0; j < m; j++)
    {
        sprintf(title, "评委%d", j + 1);
        printf("%8s", title);
    }
    printf("%10s%10s%12s\n", "最高分", "最低分", "平均分");
    printf("----------------------------------------------------------------------------------------------------\n");

    for (i = 0; i < n; i++)
    {
        printf("%4d  %-12s", s[i].rank, s[i].name);
        for (j = 0; j < m; j++)
        {
            printf("%8.1f", s[i].score[j]);
        }
        printf("%10.1f%10.1f%12.2f\n",
               s[i].max_score, s[i].min_score, s[i].average);
    }
    printf("====================================================================================================\n");
    printf("平均分 =（总分 - 最高分 - 最低分）/（评委人数 - 2）\n");
}

int main(void)
{
    struct player s[MAX_PLAYERS];
    int n, m, i;

    printf("请输入选手人数（1-%d）：", MAX_PLAYERS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_PLAYERS)
    {
        printf("选手人数不合法，程序结束。\n");
        return 1;
    }

    printf("请输入评委人数（3-%d）：", MAX_JUDGES);
    if (scanf("%d", &m) != 1 || m < 3 || m > MAX_JUDGES)
    {
        printf("评委人数不合法，程序结束。\n");
        return 1;
    }

    if (!read_players(s, n, m))
    {
        printf("\n输入不合法，程序结束。\n");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        compute_score(&s[i], m);
    }

    sort_players(s, n);
    print_players(s, n, m);

    return 0;
}
