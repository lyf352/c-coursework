#include <stdio.h>
#include <math.h>

int main()
{
    double a, b, c, x1, x2, d;

    printf("请输入三个系数：\n");
    fflush(stdout);

    if (scanf("%lf%lf%lf", &a, &b, &c) != 3) {
        printf("输入无效：需要三个数字。\n");
        return 1;
    }

    if (a != 0) {
        d = b * b - 4 * a * c;
        if (d > 0) {
            x1 = (-b + sqrt(d)) / (2 * a);
            x2 = (-b - sqrt(d)) / (2 * a);
            printf("方程有两个不相等的实根x1=%lf,x2=%lf\n", x1, x2);
        } else if (d == 0) {
            x1 = -b / (2 * a);
            printf("方程有两个相等的实根x1=x2=%lf\n", x1);
        } else {
            double re = -b / (2 * a);
            double im = sqrt(-d) / (2 * a);
            printf("方程无实根，有共轭复数根：%lf+%lfi 和 %lf-%lfi\n", re, im, re, im);
        }
    } else if (b != 0) {
        x1 = -c / b;
        printf("方程%lfx+%lf=0的解是x=%lf\n", b, c, x1);
    } else if (c == 0) {
        printf("方程0=0有无穷多解。\n");
    } else {
        printf("方程%lf=0无解。\n", c);
    }

    return 0;
}