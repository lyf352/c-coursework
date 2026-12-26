/* 实验六 第2题
 * 求 Sn = a + aa + aaa + ... + aa...a（共 n 个 a）之值。
 * a 是一位数字，n 表示位数。例：n=5、a=2 时 Sn = 2+22+222+2222+22222。
 *
 * 做法：
 *   每一项都是上一项乘 10 再加 a，边生成边累加，不用 pow 也不用字符串
 *   同时把每一项存下来，最后按题目示例的写法把整个算式打出来
 *   用 long long 累加，并给出 n 的合法范围，避免悄悄溢出
 */

#include <stdio.h>

#define MAXN 17        /* 10^17 量级仍在 64 位整数范围内 */

/* VC6（MSVC 6.0）没有 long long，用 __int64 代替；
   新版 MSVC 和 GCC 用 long long。printf 的格式符也跟着换。 */
#if defined(_MSC_VER) && _MSC_VER < 1300
#  define BIG      __int64
#  define BIG_FMT  "%I64d"
#else
#  define BIG      long long
#  define BIG_FMT  "%lld"
#endif

int main(void)
{
    int  a, n, i;
    BIG  term = 0;                 /* 当前项 */
    BIG  sum  = 0;                 /* 累加结果 */
    BIG  items[MAXN];              /* 存每一项，用于最后打印算式 */

    printf("请输入一位数字 a 和位数 n（例：2 5）：");
    fflush(stdout);
    if (scanf("%d%d", &a, &n) != 2)
    {
        printf("输入无效：需要两个整数。\n");
        return 1;
    }

    if (a < 0 || a > 9)
    {
        printf("输入无效：a 必须是 0~9 的一位数字。\n");
        return 1;
    }
    if (n < 1 || n > MAXN)
    {
        printf("输入无效：n 需在 1~%d 之间（再大会溢出 long long）。\n", MAXN);
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        term = term * 10 + a;      /* 2 → 22 → 222 → …… */
        items[i] = term;
        sum += term;
    }

    /* 按示例格式输出算式：2 + 22 + 222 + 2222 + 22222 = 24690 */
    printf("Sn = ");
    for (i = 0; i < n; i++)
    {
        if (i > 0)
            printf(" + ");
        printf(BIG_FMT, items[i]);
    }
    printf(" = " BIG_FMT "\n", sum);

    return 0;
}
