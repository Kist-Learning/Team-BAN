//Wap to calculate the compound interest for given principal, time and rate

#include<stdio.h>
#include<math.h>//for pow function

int main(){
	float p=0,t=0,r=0,ci=0;
	printf("\nEnter principle :");
	scanf("%f",&p);
	printf("\nEnter Rate :");
	scanf("%f",&r);
	printf("\nEnter time :");
	scanf("%f",&t);
	ci=p*pow(1+r/100,t)-p;//for power pow is used not ^
	printf("\nThe compound interest for the given principle is %.1f",ci);
	return 0;
}