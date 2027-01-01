//with parameter without return
//sum

#include<stdio.h>

void sum(int,int);
int main()
{
	int x=0,y=0;
	printf("Enter two numbers :");
	scanf("%d%d",&x,&y);
	sum(x,y);
	return 0;
}

void sum(int a,int b)
{
	int z=0;
	z=a+b;
	printf("\nSum :%d",z);
	
	
}