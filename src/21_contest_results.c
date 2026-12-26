#include <stdio.h>
#include <math.h>

#define MAX_PLAYERS 50
#define JUDGE_COUNT 5
#define NAME_LEN 21
#define GENDER_LEN 11
#define CLASS_LEN 51
#define EPS 1e-9

struct player
{
    int id;
    char name[NAME_LEN];
    int age;
    char gender[GENDER_LEN];
    char major_class[CLASS_LEN];
    double score[JUDGE_COUNT];
    double final_score;
    int rank;
};

int input_players(struct player s[], int n)
{
    int i, j;

    for (i = 0; i < n; i++)
    {
        printf("\n请输入第%d位选手的编号、姓名、年龄、性别、专业班级：", i + 1);
        if (scanf("%d %20s %d %10s %50s",
                  &s[i].id, s[i].name, &s[i].age,
                  s[i].gender, s[i].major_class) != 5)
        {
            return 0;
        }
        if (s[i].id <= 0 || s[i].age <= 0 || s[i].age > 120)
        {
            return 0;
        }
        printf("请输入%s的5位评委给分：", s[i].name);
        for (j = 0; j < JUDGE_COUNT; j++)
        {
            if (scanf("%lf", &s[i].score[j]) != 1)
            {
                return 0;
            }
        }
    }
    return 1;
}

void show_entered(const struct player s[], int n)
{
    int i, j;

    printf("\n【已录入的选手基本信息及评分】\n");
    printf("%-10s %-12s %-5s %-7s %-12s",
           "ID", "Name", "Age", "Gender", "Class");
    for (j = 0; j < JUDGE_COUNT; j++)
    {
        printf("%7s", j == 0 ? "J1" :
                      j == 1 ? "J2" :
                      j == 2 ? "J3" :
                      j == 3 ? "J4" : "J5");
    }
    printf("\n");

    for (i = 0; i < n; i++)
    {
        printf("%-10d %-12s %-5d %-7s %-12s",
               s[i].id, s[i].name, s[i].age, s[i].gender, s[i].major_class);
        for (j = 0; j < JUDGE_COUNT; j++)
        {
            printf("%7.1f", s[i].score[j]);
        }
        printf("\n");
    }
}

void compute_final(struct player *p)
{
    int j;
    double sum;
    double max_score;
    double min_score;

    sum = 0.0;
    max_score = p->score[0];
    min_score = p->score[0];
    for (j = 0; j < JUDGE_COUNT; j++)
    {
        sum += p->score[j];
        if (p->score[j] > max_score)
        {
            max_score = p->score[j];
        }
        if (p->score[j] < min_score)
        {
            min_score = p->score[j];
        }
    }
    p->final_score = (sum - max_score - min_score) / (JUDGE_COUNT - 2);
}

void sort_players(struct player s[], int n)
{
    int i, j;
    struct player temp;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1 - i; j++)
        {
            if (s[j].final_score + EPS < s[j + 1].final_score)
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
        if (fabs(s[i].final_score - s[i - 1].final_score) < EPS)
        {
            s[i].rank = s[i - 1].rank;
        }
        else
        {
            s[i].rank = i + 1;
        }
    }
}

void show_report(const struct player s[], int n)
{
    int i, j;

    printf("\n【选手最后得分及名次】\n");
    printf("%-4s %-10s %-12s %-5s %-7s %-12s",
           "Rank", "ID", "Name", "Age", "Gender", "Class");
    for (j = 0; j < JUDGE_COUNT; j++)
    {
        printf("%7s", j == 0 ? "J1" :
                      j == 1 ? "J2" :
                      j == 2 ? "J3" :
                      j == 3 ? "J4" : "J5");
    }
    printf("%9s\n", "Final");

    for (i = 0; i < n; i++)
    {
        printf("%-4d %-10d %-12s %-5d %-7s %-12s",
               s[i].rank, s[i].id, s[i].name, s[i].age,
               s[i].gender, s[i].major_class);
        for (j = 0; j < JUDGE_COUNT; j++)
        {
            printf("%7.1f", s[i].score[j]);
        }
        printf("%9.2f\n", s[i].final_score);
    }
    printf("最后得分 =（5位评委总分 - 最高分 - 最低分）/ 3\n");
}

int main(void)
{
    struct player players[MAX_PLAYERS];
    int n, i;

    printf("请输入选手人数（1-%d）：", MAX_PLAYERS);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_PLAYERS)
    {
        printf("输入不合法，程序结束。\n");
        return 1;
    }

    if (!input_players(players, n))
    {
        printf("\n输入不合法，程序结束。\n");
        return 1;
    }

    show_entered(players, n);
    for (i = 0; i < n; i++)
    {
        compute_final(&players[i]);
    }
    sort_players(players, n);
    show_report(players, n);

    return 0;
}
