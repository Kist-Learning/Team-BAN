#include <stdio.h>
#include <math.h>
#include <string.h>

#define PI      3.14159265358979323846
#define EPSILON 1e-6

/* -------------------- Helper Functions -------------------- */

void clear_input_buffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

double to_radians(double degrees)
{
    return degrees * (PI / 180.0);
}

double to_degrees(double radians)
{
    return radians * (180.0 / PI);
}

unsigned long long factorial(int n)
{
    unsigned long long fact = 1;
    for (int i = 1; i <= n; i++)
        fact *= i;
    return fact;
}

void print_result(const char *label, double value, const char *unit)
{
    printf("\n  +------------------------------------------+\n");
    if (unit && unit[0] != '\0')
        printf("  |  %-17s : %13.2f %-5s |\n", label, value, unit);
    else
        printf("  |  %-17s : %19.2f |\n", label, value);
    printf("  +------------------------------------------+\n");
}

void print_error(const char *message)
{
    printf("\n  [!] Error: %s\n", message);
}

void print_menu(void)
{
    printf("\n");
    printf("  +==========================================+\n");
    printf("  |           SCIENTIFIC CALCULATOR          |\n");
    printf("  +==========================================+\n");
    printf("  |  BASIC OPERATIONS (2 numbers)            |\n");
    printf("  |    +    Addition       -    Subtraction  |\n");
    printf("  |    *    Multiply       /    Division     |\n");
    printf("  |    %%    Percentage     m    Remainder    |\n");
    printf("  |    p    Power (a^b)                      |\n");
    printf("  +------------------------------------------+\n");
    printf("  |  POWERS, ROOTS & LOGS (1 number)         |\n");
    printf("  |    s    Square         c    Cube         |\n");
    printf("  |    sr   Square Root    cr   Cube Root    |\n");
    printf("  |    ln   Natural Log    log  Log Base 10  |\n");
    printf("  |    f    Factorial      a    Absolute     |\n");
    printf("  +------------------------------------------+\n");
    printf("  |  TRIGONOMETRY - Degrees (1 number)       |\n");
    printf("  |    sin  Sine           asin Inv. Sine    |\n");
    printf("  |    cos  Cosine         acos Inv. Cosine  |\n");
    printf("  |    tan  Tangent        atan Inv. Tangent |\n");
    printf("  +==========================================+\n\n");
}

/* -------------------- Operation Logic -------------------- */

int is_binary_op(const char *op)
{
    return strcmp(op, "+") == 0 || strcmp(op, "-") == 0 ||
           strcmp(op, "*") == 0 || strcmp(op, "/") == 0 ||
           strcmp(op, "%") == 0 || strcmp(op, "m") == 0 ||
           strcmp(op, "p") == 0;
}

/* Returns 1 if op was handled as a unary operation, 0 otherwise */
int calculate_unary(const char *op, double a)
{
    if (strcmp(op, "sr") == 0)
    {
        if (a >= 0) print_result("Square Root", sqrt(a), "");
        else        print_error("Cannot calculate square root of a negative number.");
    }
    else if (strcmp(op, "cr") == 0)
    {
        print_result("Cube Root", cbrt(a), "");
    }
    else if (strcmp(op, "ln") == 0)
    {
        if (a > 0)  print_result("Natural Log", log(a), "");
        else        print_error("Natural logarithm is only defined for positive numbers.");
    }
    else if (strcmp(op, "log") == 0)
    {
        if (a > 0)  print_result("Log Base 10", log10(a), "");
        else        print_error("Logarithm is only defined for positive numbers.");
    }
    else if (strcmp(op, "sin") == 0)
    {
        print_result("Sine", sin(to_radians(a)), "");
    }
    else if (strcmp(op, "cos") == 0)
    {
        print_result("Cosine", cos(to_radians(a)), "");
    }
    else if (strcmp(op, "tan") == 0)
    {
        double rad = to_radians(a);
        if (fabs(cos(rad)) < EPSILON)
            print_error("Tangent is undefined at this angle.");
        else
            print_result("Tangent", tan(rad), "");
    }
    else if (strcmp(op, "asin") == 0)
    {
        if (a >= -1 && a <= 1) print_result("Inverse Sine", to_degrees(asin(a)), "deg");
        else                   print_error("Inverse sine input must be between -1 and 1.");
    }
    else if (strcmp(op, "acos") == 0)
    {
        if (a >= -1 && a <= 1) print_result("Inverse Cosine", to_degrees(acos(a)), "deg");
        else                   print_error("Inverse cosine input must be between -1 and 1.");
    }
    else if (strcmp(op, "atan") == 0)
    {
        print_result("Inverse Tangent", to_degrees(atan(a)), "deg");
    }
    else if (strcmp(op, "f") == 0)
    {
        if (a < 0 || a > 20 || floor(a) != a)
        {
            print_error("Factorial is only supported for integers from 0 to 20.");
        }
        else
        {
            printf("\n  +------------------------------------------+\n");
            printf("  |  %-17s : %19llu |\n", "Factorial", factorial((int)a));
            printf("  +------------------------------------------+\n");
        }
    }
    else if (strcmp(op, "a") == 0)
    {
        print_result("Absolute Value", fabs(a), "");
    }
    else if (strcmp(op, "s") == 0)
    {
        print_result("Square", a * a, "");
    }
    else if (strcmp(op, "c") == 0)
    {
        print_result("Cube", a * a * a, "");
    }
    else
    {
        return 0;
    }

    return 1;
}

void calculate_binary(const char *op, double a, double b)
{
    if (strcmp(op, "+") == 0)
        print_result("Sum", a + b, "");
    else if (strcmp(op, "-") == 0)
        print_result("Difference", a - b, "");
    else if (strcmp(op, "*") == 0)
        print_result("Product", a * b, "");
    else if (strcmp(op, "/") == 0)
    {
        if (b != 0) print_result("Quotient", a / b, "");
        else        print_error("Cannot divide by zero.");
    }
    else if (strcmp(op, "%") == 0)
    {
        if (b != 0) print_result("Percentage", (a / b) * 100.0, "%");
        else        print_error("Cannot calculate percentage with zero.");
    }
    else if (strcmp(op, "m") == 0)
    {
        if (b != 0) print_result("Remainder", fmod(a, b), "");
        else        print_error("Cannot calculate remainder with zero.");
    }
    else if (strcmp(op, "p") == 0)
    {
        print_result("Power", pow(a, b), "");
    }
}

/* -------------------- Main Program -------------------- */

int main(void)
{
    double a, b;
    char op[8];
    char choice;

    do
    {
        print_menu();

        printf("  Enter first number   : ");
        if (scanf("%lf", &a) != 1)
        {
            clear_input_buffer();
            print_error("Invalid number entered.");
        }
        else
        {
            printf("  Enter operator       : ");
            if (scanf("%7s", op) != 1)
            {
                clear_input_buffer();
                print_error("Invalid operator entered.");
            }
            else if (!calculate_unary(op, a))
            {
                if (!is_binary_op(op))
                {
                    print_error("Invalid operator.");
                }
                else
                {
                    printf("  Enter second number  : ");
                    if (scanf("%lf", &b) != 1)
                    {
                        clear_input_buffer();
                        print_error("Invalid number entered.");
                    }
                    else
                    {
                        calculate_binary(op, a, b);
                    }
                }
            }
        }

        do
        {
            printf("\n  Do another calculation? (y/n): ");
            if (scanf(" %c", &choice) != 1)
            {
                choice = 'n';
                break;
            }
            clear_input_buffer();
        } while (choice != 'y' && choice != 'Y' && choice != 'n' && choice != 'N');

    } while (choice == 'y' || choice == 'Y');

    printf("\n  Thank you for using the Scientific Calculator!\n\n");
    return 0;
}