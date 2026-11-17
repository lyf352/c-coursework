#include <stdio.h>

int main(void)
{
	int i, j;			/* C89 要求：变量声明必须在函数开头 */

	i = 1;				/* 行：被乘数 1~9 */
	while (i <= 9)
	{
		j = 1;			/* 列：每行都从 1 重新开始 */
		while (j <= i)		/* 下三角：第 i 行只输出 i 个式子 */
		{
			printf("%d*%d=%-3d", j, i, j * i);
			j++;
		}
		printf("\n");
		i++;
	}

	return 0;
}
