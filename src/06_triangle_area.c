#include <stdio.h>
#include <math.h>

int main() {
    double a, b, c, p, s;
    
    printf("请输入三角形的三条边a, b, c: ");
    fflush(stdout);
    scanf("%lf %lf %lf", &a, &b, &c);
    
    if (a + b > c && a + c > b && b + c > a) {
        p = (a + b + c) / 2.0;
        s = sqrt(p * (p - a) * (p - b) * (p - c));
        printf("三角形ABC的面积为: %.2lf\n", s);
    } else {
        printf("输入的三条边无法构成三角形！\n");
    }
    
    return 0;
}