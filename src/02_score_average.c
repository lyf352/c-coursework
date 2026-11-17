#include <stdio.h>
int main (){
	double a,b,c;
	double sum,average;
	printf ("请输入评委的打分：");
	fflush(stdout);
	scanf ("%lf%lf%lf",&a,&b,&c);
    sum=a+b+c;
	average=sum/3.0;
	average=(int)(average*10)/10.0;


	printf("选手的总分是%.1lf\n",sum);
	printf("选手的平均分是%.1lf\n",average);
	
    return 0;
}