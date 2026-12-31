#include <stdio.h>
#include <math.h>

int main()
{
    float a, b;
    int i;
    unsigned long long fact = 1;
    char op[5];

    printf("Enter first number: ");
    scanf("%f", &a);

    printf("Enter operator (+, -, *, /, %%, s, c, p, sr, cr, f, a, ln, log, sin, cos, tan, asin, acos, atan, m): ");
    scanf("%4s", op);

    if(op[0] == 's' && op[1] == 'r' && op[2] == '\0')
    {
        if(a >= 0)
            printf("Square Root = %.2f", sqrt(a));
        else
            printf("Cannot calculate square root of a negative number!");
    }
    else if(op[0] == 'c' && op[1] == 'r' && op[2] == '\0')
    {
        printf("Cube Root = %.2f", cbrt(a));
    }
    else if(op[0] == 'l' && op[1] == 'n' && op[2] == '\0')
    {
        if(a > 0)
            printf("Natural Logarithm = %.2f", log(a));
        else
            printf("Natural logarithm is only defined for positive numbers!");
    }
    else if(op[0] == 'l' && op[1] == 'o' && op[2] == 'g' && op[3] == '\0')
    {
        if(a > 0)
            printf("Logarithm Base 10 = %.2f", log10(a));
        else
            printf("Logarithm is only defined for positive numbers!");
    }
    else if(op[0] == 's' && op[1] == 'i' && op[2] == 'n' && op[3] == '\0')
    {
        printf("Sine = %.2f", sin(a * 3.14159265358979323846 / 180));
    }
    else if(op[0] == 'c' && op[1] == 'o' && op[2] == 's' && op[3] == '\0')
    {
        printf("Cosine = %.2f", cos(a * 3.14159265358979323846 / 180));
    }
    else if(op[0] == 't' && op[1] == 'a' && op[2] == 'n' && op[3] == '\0')
    {
        if(fabs(cos(a * 3.14159265358979323846 / 180)) < 0.000001)
            printf("Tangent is undefined at this angle!");
        else
            printf("Tangent = %.2f", tan(a * 3.14159265358979323846 / 180));
    }
    else if(op[0] == 'a' && op[1] == 's' && op[2] == 'i' && op[3] == 'n' && op[4] == '\0')
    {
        if(a >= -1 && a <= 1)
            printf("Inverse Sine = %.2f degrees", asin(a) * 180 / 3.14159265358979323846);
        else
            printf("Inverse sine input must be between -1 and 1!");
    }
    else if(op[0] == 'a' && op[1] == 'c' && op[2] == 'o' && op[3] == 's' && op[4] == '\0')
    {
        if(a >= -1 && a <= 1)
            printf("Inverse Cosine = %.2f degrees", acos(a) * 180 / 3.14159265358979323846);
        else
            printf("Inverse cosine input must be between -1 and 1!");
    }
    else if(op[0] == 'a' && op[1] == 't' && op[2] == 'a' && op[3] == 'n' && op[4] == '\0')
    {
        printf("Inverse Tangent = %.2f degrees", atan(a) * 180 / 3.14159265358979323846);
    }
    else if(op[0] == 'f' && op[1] == '\0')
    {
        if(a < 0 || a != (int)a || a > 20)
        {
            printf("Factorial is only supported for integers from 0 to 20!");
        }
        else
        {
            for(i = 1; i <= (int)a; i++)
            {
                fact = fact * i;
            }

            printf("Factorial = %llu", fact);
        }
    }
    else if(op[0] == 'a' && op[1] == '\0')
    {
        printf("Absolute Value = %.2f", fabs(a));
    }
    else if(op[0] == 's' && op[1] == '\0')
    {
        printf("Square = %.2f", a * a);
    }
    else if(op[0] == 'c' && op[1] == '\0')
    {
        printf("Cube = %.2f", a * a * a);
    }
    else
    {
        printf("Enter second number: ");
        scanf("%f", &b);

        switch(op[0])
        {
            case '+':
                printf("Result = %.2f", a + b);
                break;

            case '-':
                printf("Result = %.2f", a - b);
                break;

            case '*':
                printf("Result = %.2f", a * b);
                break;

            case '/':
                if(b != 0)
                    printf("Result = %.2f", a / b);
                else
                    printf("Cannot divide by zero!");
                break;

            case '%':
                if(b != 0)
                    printf("Percentage = %.2f%%", (a / b) * 100);
                else
                    printf("Cannot calculate percentage with zero!");
                break;

            case 'm':
                if(b != 0)
                    printf("Remainder = %.2f", fmod(a, b));
                else
                    printf("Cannot calculate remainder with zero!");
                break;

            case 'p':
                printf("Power = %.2f", pow(a, b));
                break;

            default:
                printf("Invalid operator!");
        }
    }

    return 0;
}