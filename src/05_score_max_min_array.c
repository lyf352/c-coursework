/* ------------------------------------------------------------
 * 题目：找出评委打分中的最高分和最低分
 *   1. 输入评委人数 n
 *   2. 依次输入 n 位评委的打分
 *   3. 输出该选手的最高分和最低分
 * ------------------------------------------------------------ */
#include <stdio.h>

#define MAX_JUDGES 1000

int main(void)
{
    int n, i;
    double max, min;
    double scores[MAX_JUDGES];

    printf("请输入评委人数：\n");
    fflush(stdout);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_JUDGES) {
        printf("评委人数无效，应为 1 到 %d 之间的整数。\n", MAX_JUDGES);
        return 1;
    }

    printf("请输入%d位评委的打分（空格或回车分隔）：\n", n);
    fflush(stdout);

    for (i = 0; i < n; i++) {
        if (scanf("%lf", &scores[i]) != 1) {
            printf("第%d个分数读取失败。\n", i + 1);
            return 1;
        }
    }

    /* 先把输入的打分回显一遍 */
    printf("各评委打分为：");
    for (i = 0; i < n; i++) {
        printf("%.2lf ", scores[i]);
    }
    printf("\n");

    /* 用第一个分数初始化，再逐个比较 */
    max = scores[0];
    min = scores[0];
    for (i = 1; i < n; i++) {
        if (scores[i] > max) max = scores[i];
        if (scores[i] < min) min = scores[i];
    }

    printf("该选手的最高分是：%.2lf\n", max);
    printf("该选手的最低分是：%.2lf\n", min);

    return 0;
}