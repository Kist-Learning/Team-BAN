#include <stdio.h>
#include <math.h>

int main()
{
    float p = 0, t = 0, r = 0, ci = 0;
    printf("Enter the values of p, t and r: ");
    scanf("%f %f %f", &p, &t, &r);

    ci = p * pow(1 + r / 100, t) - p;

    printf("Compound Interest = %f \n", ci);

    return 0;
}
