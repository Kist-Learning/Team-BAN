#include <stdio.h>
#include <math.h>

int main()
{
    float a = 0, b = 0, c = 0, d = 0, r1 = 0, r2 = 0, rpart = 0, ipart = 0;
    printf("Enter coefficients a, b and c: ");
    scanf("%f %f %f", &a, &b, &c);
    d = b * b - 4 * a * c;

    a == 0 ? printf("it is not a quadratic equation") : d > 0 ? r1 = (-b + sqrt(d)) / (2 * a),
                                                                r2 = (-b - sqrt(d)) / (2 * a),
                                                                printf(" real and different roots are = %f and %f", r1, r2) :

        d == 0 ? r1 = r2 = -b / (2 * a), printf("the real and imaginary roots are same so the roots are = %f ", r1) : r1 = ;
    return 0;
}