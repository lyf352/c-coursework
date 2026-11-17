
#include <stdio.h>

int main()
{
    float score[5];          
    float max, min, sum, avg;
    int i;

    printf("请输入5个评委的打分（用空格或回车分隔）：\n");

    for (i = 0; i < 5; i++)
    {    


        printf("请输入第%d位评委的打分\n",i+1);
        scanf("%f", &score[i]);
		while(score[i]>100||score[i]<0)
		{
		printf("输入的评委分数有误，请重新输入\n");
		printf("请输入第%d位评委的打分\n",i+1);
        scanf("%f", &score[i]);
		}
    }

    max = score[0];
    min = score[0];
    sum = 0.0f;

    for (i = 0; i < 5; i++)
    {
        if (score[i] > max)
        {
            max = score[i];
        }
        if (score[i] < min)
        {
            min = score[i];
        }
        sum = sum + score[i];
    }

    avg = (sum - max - min) / 3.0f;   

    printf("\n五个评委的打分：");
    for (i = 0; i < 5; i++)
    {
        printf("%.1f ", score[i]);
		if((i+1)%5==0)printf("\n");
    }
    printf("\n最高分：%.1f\n", max);
    printf("最低分：%.1f\n", min);
    printf("去掉一个最高分和一个最低分后，平均分为：%.2f\n", avg);

    
}