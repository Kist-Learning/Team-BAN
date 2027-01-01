//without parameter and without return
//sum

#include<stdio.h>

void sum();

int main()
{
	sum();
	return 0;
}

void sum()
{
	int a=0,b=0,c=0;
	printf("Enter the two numbers :");
	scanf("%d%d",&a,&b);
	c=a+b;
	printf("\nThe sum is %d",c);

}