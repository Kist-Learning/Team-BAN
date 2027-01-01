//With parameter and with return
//sum

#include<stdio.h>

int sum(int,int);//function declaration
int main()
{
	int n1=0,n2=0,res=0;
	printf("enter the two numbers: ");
	scanf("%d%d",&n1,&n2);
	res=sum(n1,n2);//function call
	printf("\nthe sum is %d",res);
	return 0;
}
//function definition
int sum(int x,int y)
{
	int z=0;
	z=x+y;
	return z;
}