
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define PI          3.14159265358979323846
#define EPSILON     1e-6
#define MAX_HISTORY 50
#define ENTRY_SIZE  64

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

void add_history(char history[][ENTRY_SIZE], int *count, const char *entry)
{
    if (*count < MAX_HISTORY)
    {
        snprintf(history[*count], ENTRY_SIZE, "%s", entry);
        (*count)++;
    }
    else
    {
        for (int i = 1; i < MAX_HISTORY; i++)
            strcpy(history[i - 1], history[i]);

        snprintf(history[MAX_HISTORY - 1], ENTRY_SIZE, "%s", entry);
    }
}

void clear_history(int *count)
{
    if (*count == 0)
    {
        printf("\n  [*] History is already empty.\n");
    }
    else
    {
        *count = 0;
        printf("\n  [*] Calculation history cleared.\n");
    }
}

void save_result(char history[][ENTRY_SIZE], int *count, const char *entry,
                 double value, double *last_ans, int *has_ans)
{
    add_history(history, count, entry);
    *last_ans = value;
    *has_ans = 1;
}

void print_history(char history[][ENTRY_SIZE], int count)
{
    printf("\n");
    printf("  +==========================================+\n");
    printf("  |           CALCULATION HISTORY            |\n");
    printf("  +==========================================+\n");

    if (count == 0)
    {
        printf("  |  No calculations yet.                    |\n");
    }
    else
    {
        for (int i = 0; i < count; i++)
            printf("  | %2d. %-36.36s |\n", i + 1, history[i]);
    }

    printf("  +==========================================+\n");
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

int parse_number(const char *input, double *out, double last_ans, int has_ans)
{
    if (strcmp(input, "ans") == 0 || strcmp(input, "ANS") == 0)
    {
        if (!has_ans)
        {
            print_error("No previous answer yet.");
            return 0;
        }

        *out = last_ans;
        return 1;
    }

    char *endptr;
    double val = strtod(input, &endptr);

    if (endptr == input || *endptr != '\0' || !isfinite(val))
    {
        print_error("Invalid number entered.");
        return 0;
    }

    *out = val;
    return 1;
}

/* -------------------- Calculator Menu -------------------- */

void print_menu(void)
{
    printf("\n");
    printf("  +==================================================+\n");
    printf("  |                                                  |\n");
    printf("  |             SCIENTIFIC CALCULATOR                |\n");
    printf("  |                                                  |\n");
    printf("  +==================================================+\n");

    printf("  |                 BASIC OPERATIONS                 |\n");
    printf("  +==================================================+\n");
    printf("  |   +       Addition                               |\n");
    printf("  |   -       Subtraction                            |\n");
    printf("  |   *       Multiplication                         |\n");
    printf("  |   /       Division                               |\n");
    printf("  |   %%      Percentage                             |\n");
    printf("  |   m       Modulus (Remainder)                    |\n");
    printf("  |   p       Power (Raise to a Power)               |\n");

    printf("  +--------------------------------------------------+\n");
    printf("  |               POWERS AND ROOTS                   |\n");
    printf("  +--------------------------------------------------+\n");
    printf("  |   s       Square (x^2)                           |\n");
    printf("  |   c       Cube (x^3)                             |\n");
    printf("  |   sr      Square Root                            |\n");
    printf("  |   cr      Cube Root                              |\n");
    printf("  |   a       Absolute Value                         |\n");

    printf("  +--------------------------------------------------+\n");
    printf("  |                  LOGARITHMS                      |\n");
    printf("  +--------------------------------------------------+\n");
    printf("  |   ln      Natural Logarithm                      |\n");
    printf("  |   log     Logarithm (Base 10)                    |\n");

    printf("  +--------------------------------------------------+\n");
    printf("  |                  TRIGONOMETRY                    |\n");
    printf("  +--------------------------------------------------+\n");
    printf("  |   sin     Sine                                   |\n");
    printf("  |   cos     Cosine                                 |\n");
    printf("  |   tan     Tangent                                |\n");
    printf("  |   asin    Inverse Sine                           |\n");
    printf("  |   acos    Inverse Cosine                         |\n");
    printf("  |   atan    Inverse Tangent                        |\n");
    printf("  |   NOTE: All angles are in DEGREES.               |\n");

    printf("  +--------------------------------------------------+\n");
    printf("  |                 OTHER FUNCTIONS                  |\n");
    printf("  +--------------------------------------------------+\n");
    printf("  |   f       Factorial                              |\n");

    printf("  +--------------------------------------------------+\n");
    printf("  |                 CALCULATOR TOOLS                 |\n");
    printf("  +--------------------------------------------------+\n");
    printf("  |   ans     Use Previous Answer                    |\n");
    printf("  |   h       View Calculation History               |\n");
    printf("  |   clr     Clear Calculation History              |\n");
    printf("  |   q       Quit Calculator                        |\n");

    printf("  +--------------------------------------------------+\n");
    printf("  |                    HOW TO USE                    |\n");
    printf("  +--------------------------------------------------+\n");
    printf("  |   1. Enter your first number.                     |\n");
    printf("  |   2. Choose an operator from above.               |\n");
    printf("  |   3. Enter second number if required.             |\n");
    printf("  |   4. View your calculation result.                |\n");
    printf("  +==================================================+\n\n");
}

/* -------------------- Operation Logic -------------------- */

int is_binary_op(const char *op)
{
    return strcmp(op, "+") == 0 || strcmp(op, "-") == 0 ||
           strcmp(op, "*") == 0 || strcmp(op, "/") == 0 ||
           strcmp(op, "%") == 0 || strcmp(op, "m") == 0 ||
           strcmp(op, "p") == 0;
}

/* Unary Operations */

int calculate_unary(const char *op, double a, char history[][ENTRY_SIZE],
                    int *count, double *last_ans, int *has_ans)
{
    char entry[ENTRY_SIZE];
    double res;

    if (strcmp(op, "sr") == 0)
    {
        if (a >= 0)
        {
            res = sqrt(a);
            print_result("Square Root", res, "");
            snprintf(entry, ENTRY_SIZE, "sqrt(%.2f) = %.2f", a, res);
            save_result(history, count, entry, res, last_ans, has_ans);
        }
        else
            print_error("Cannot calculate square root of a negative number.");
    }
    else if (strcmp(op, "cr") == 0)
    {
        res = cbrt(a);
        print_result("Cube Root", res, "");
        snprintf(entry, ENTRY_SIZE, "cbrt(%.2f) = %.2f", a, res);
        save_result(history, count, entry, res, last_ans, has_ans);
    }
    else if (strcmp(op, "ln") == 0)
    {
        if (a > 0)
        {
            res = log(a);
            print_result("Natural Log", res, "");
            snprintf(entry, ENTRY_SIZE, "ln(%.2f) = %.2f", a, res);
            save_result(history, count, entry, res, last_ans, has_ans);
        }
        else
            print_error("Natural logarithm is only defined for positive numbers.");
    }
    else if (strcmp(op, "log") == 0)
    {
        if (a > 0)
        {
            res = log10(a);
            print_result("Log Base 10", res, "");
            snprintf(entry, ENTRY_SIZE, "log10(%.2f) = %.2f", a, res);
            save_result(history, count, entry, res, last_ans, has_ans);
        }
        else
            print_error("Logarithm is only defined for positive numbers.");
    }
    else if (strcmp(op, "sin") == 0)
    {
        res = sin(to_radians(a));
        print_result("Sine", res, "");
        snprintf(entry, ENTRY_SIZE, "sin(%.2f deg) = %.2f", a, res);
        save_result(history, count, entry, res, last_ans, has_ans);
    }
    else if (strcmp(op, "cos") == 0)
    {
        res = cos(to_radians(a));
        print_result("Cosine", res, "");
        snprintf(entry, ENTRY_SIZE, "cos(%.2f deg) = %.2f", a, res);
        save_result(history, count, entry, res, last_ans, has_ans);
    }
    else if (strcmp(op, "tan") == 0)
    {
        double rad = to_radians(a);

        if (fabs(cos(rad)) < EPSILON)
            print_error("Tangent is undefined at this angle.");
        else
        {
            res = tan(rad);
            print_result("Tangent", res, "");
            snprintf(entry, ENTRY_SIZE, "tan(%.2f deg) = %.2f", a, res);
            save_result(history, count, entry, res, last_ans, has_ans);
        }
    }
    else if (strcmp(op, "asin") == 0)
    {
        if (a >= -1 && a <= 1)
        {
            res = to_degrees(asin(a));
            print_result("Inverse Sine", res, "deg");
            snprintf(entry, ENTRY_SIZE, "asin(%.2f) = %.2f deg", a, res);
            save_result(history, count, entry, res, last_ans, has_ans);
        }
        else
            print_error("Inverse sine input must be between -1 and 1.");
    }
    else if (strcmp(op, "acos") == 0)
    {
        if (a >= -1 && a <= 1)
        {
            res = to_degrees(acos(a));
            print_result("Inverse Cosine", res, "deg");
            snprintf(entry, ENTRY_SIZE, "acos(%.2f) = %.2f deg", a, res);
            save_result(history, count, entry, res, last_ans, has_ans);
        }
        else
            print_error("Inverse cosine input must be between -1 and 1.");
    }
    else if (strcmp(op, "atan") == 0)
    {
        res = to_degrees(atan(a));
        print_result("Inverse Tangent", res, "deg");
        snprintf(entry, ENTRY_SIZE, "atan(%.2f) = %.2f deg", a, res);
        save_result(history, count, entry, res, last_ans, has_ans);
    }
    else if (strcmp(op, "f") == 0)
    {
        if (a < 0 || a > 20 || floor(a) != a)
        {
            print_error("Factorial is only supported for integers from 0 to 20.");
        }
        else
        {
            unsigned long long fact = factorial((int)a);

            printf("\n  +------------------------------------------+\n");
            printf("  |  %-17s : %19llu |\n", "Factorial", fact);
            printf("  +------------------------------------------+\n");

            snprintf(entry, ENTRY_SIZE, "%d! = %llu", (int)a, fact);
            save_result(history, count, entry, (double)fact, last_ans, has_ans);
        }
    }
    else if (strcmp(op, "a") == 0)
    {
        res = fabs(a);
        print_result("Absolute Value", res, "");
        snprintf(entry, ENTRY_SIZE, "|%.2f| = %.2f", a, res);
        save_result(history, count, entry, res, last_ans, has_ans);
    }
    else if (strcmp(op, "s") == 0)
    {
        res = a * a;
        print_result("Square", res, "");
        snprintf(entry, ENTRY_SIZE, "(%.2f)^2 = %.2f", a, res);
        save_result(history, count, entry, res, last_ans, has_ans);
    }
    else if (strcmp(op, "c") == 0)
    {
        res = a * a * a;
        print_result("Cube", res, "");
        snprintf(entry, ENTRY_SIZE, "(%.2f)^3 = %.2f", a, res);
        save_result(history, count, entry, res, last_ans, has_ans);
    }
    else
    {
        return 0;
    }

    return 1;
}

/* Binary Operations */

void calculate_binary(const char *op, double a, double b, char history[][ENTRY_SIZE],
                      int *count, double *last_ans, int *has_ans)
{
    char entry[ENTRY_SIZE];
    double res;

    if (strcmp(op, "+") == 0)
    {
        res = a + b;
        print_result("Sum", res, "");
        snprintf(entry, ENTRY_SIZE, "%.2f + %.2f = %.2f", a, b, res);
        save_result(history, count, entry, res, last_ans, has_ans);
    }
    else if (strcmp(op, "-") == 0)
    {
        res = a - b;
        print_result("Difference", res, "");
        snprintf(entry, ENTRY_SIZE, "%.2f - %.2f = %.2f", a, b, res);
        save_result(history, count, entry, res, last_ans, has_ans);
    }
    else if (strcmp(op, "*") == 0)
    {
        res = a * b;
        print_result("Product", res, "");
        snprintf(entry, ENTRY_SIZE, "%.2f * %.2f = %.2f", a, b, res);
        save_result(history, count, entry, res, last_ans, has_ans);
    }
    else if (strcmp(op, "/") == 0)
    {
        if (b != 0)
        {
            res = a / b;
            print_result("Quotient", res, "");
            snprintf(entry, ENTRY_SIZE, "%.2f / %.2f = %.2f", a, b, res);
            save_result(history, count, entry, res, last_ans, has_ans);
        }
        else
            print_error("Cannot divide by zero.");
    }
    else if (strcmp(op, "%") == 0)
    {
        if (b != 0)
        {
            res = (a / b) * 100.0;
            print_result("Percentage", res, "%");
            snprintf(entry, ENTRY_SIZE, "%.2f / %.2f = %.2f%%", a, b, res);
            save_result(history, count, entry, res, last_ans, has_ans);
        }
        else
            print_error("Cannot calculate percentage with zero.");
    }
    else if (strcmp(op, "m") == 0)
    {
        if (b != 0)
        {
            res = fmod(a, b);
            print_result("Remainder", res, "");
            snprintf(entry, ENTRY_SIZE, "%.2f mod %.2f = %.2f", a, b, res);
            save_result(history, count, entry, res, last_ans, has_ans);
        }
        else
            print_error("Cannot calculate remainder with zero.");
    }
    else if (strcmp(op, "p") == 0)
    {
        res = pow(a, b);

        if (isfinite(res))
        {
            print_result("Power", res, "");
            snprintf(entry, ENTRY_SIZE, "%.2f ^ %.2f = %.2f", a, b, res);
            save_result(history, count, entry, res, last_ans, has_ans);
        }
        else
            print_error("Result is outside the supported range.");
    }
}

/* -------------------- Main Program -------------------- */

int main(void)
{
    double a, b;
    double last_ans = 0.0;

    int has_ans = 0;

    char input[32];
    char op[8];
    char choice = 'y';

    char history[MAX_HISTORY][ENTRY_SIZE];
    int history_count = 0;

    do
    {
        print_menu();

        printf("  Enter first number or command (ans/h/clr/q): ");

        if (scanf("%31s", input) != 1)
            break;

        if (strcmp(input, "q") == 0 || strcmp(input, "Q") == 0)
            break;

        if (strcmp(input, "h") == 0 || strcmp(input, "H") == 0)
        {
            clear_input_buffer();
            print_history(history, history_count);
            continue;
        }

        if (strcmp(input, "clr") == 0 || strcmp(input, "CLR") == 0)
        {
            clear_input_buffer();
            clear_history(&history_count);
            continue;
        }

        if (!parse_number(input, &a, last_ans, has_ans))
        {
            clear_input_buffer();
        }
        else
        {
            printf("  Enter operator       : ");

            if (scanf("%7s", op) != 1)
            {
                clear_input_buffer();
                print_error("Invalid operator entered.");
            }
            else if (!calculate_unary(op, a, history, &history_count,
                                      &last_ans, &has_ans))
            {
                if (!is_binary_op(op))
                {
                    print_error("Invalid operator.");
                }
                else
                {
                    printf("  Enter second number  : ");

                    if (scanf("%31s", input) != 1)
                    {
                        clear_input_buffer();
                        print_error("Invalid number entered.");
                    }
                    else if (!parse_number(input, &b, last_ans, has_ans))
                    {
                        clear_input_buffer();
                    }
                    else
                    {
                        calculate_binary(op, a, b, history, &history_count,
                                         &last_ans, &has_ans);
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

        } while (choice != 'y' && choice != 'Y' &&
                 choice != 'n' && choice != 'N');

    } while (choice == 'y' || choice == 'Y');

    printf("\n  Thank you for using the Scientific Calculator!\n\n");

    return 0;
}
