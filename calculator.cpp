#include <stdio.h>
#include <math.h>
#include <string.h>

int main()
{
    float a, b;
    char op[3];

    printf("Enter first number: ");
    scanf("%f", &a);

    printf("Enter operator (+, -, *, /, %%, s, c, p, sr, cr): ");
    scanf("%2s", op);

    if(strcmp(op, "s") == 0)
    {
        printf("Square = %.2f", a * a);
    }
    else if(strcmp(op, "c") == 0)
    {
        printf("Cube = %.2f", a * a * a);
    }
    else if(strcmp(op, "sr") == 0)
    {
        if(a >= 0)
            printf("Square Root = %.2f", sqrt(a));
        else
            printf("Cannot calculate square root of a negative number!");
    }
    else if(strcmp(op, "cr") == 0)
    {
        printf("Cube Root = %.2f", cbrt(a));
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

            case 'p':
                printf("Power = %.2f", pow(a, b));
                break;

            default:
                printf("Invalid operator!");
        }
    }

    return 0;
}