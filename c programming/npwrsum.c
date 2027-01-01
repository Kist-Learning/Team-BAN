//without parameter with return

#include<stdio.h>

int sum();
int main()
{
	int res;
	res=sum();
	printf("\nThe sum is %d",res);
	return 0;
}

int sum()
{
	int a=0,b=0,c=0;
	printf("Enter the two numbers :");
	scanf("%d%d",&a,&b);
	c=a+b;
	return c;
}