#include <stdio.h>
#include <math.h>

int main()
{
    float a, b;
    char op;

    printf("Enter first number: ");
    scanf("%f", &a);

    printf("Enter operator (+, -, *, /, %%, s, c, p): ");
    scanf(" %c", &op);

    if(op == 's')
    {
        printf("Square = %.2f", a * a);
    }
    else if(op == 'c')
    {
        printf("Cube = %.2f", a * a * a);
    }
    else
    {
        printf("Enter second number: ");
        scanf("%f", &b);

        switch(op)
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