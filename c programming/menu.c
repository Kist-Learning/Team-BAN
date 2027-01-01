#include <stdio.h>
#include <math.h>
int main()
{
    int choice = 0, a = 0, b = 0;
    float p = 0, t = 0, r = 0, ci = 0, si = 0;
    char o = 'y';
    printf("Menu:\n");
    printf("1. Calculate Compound Interest\n");
    printf("2. Calculate Simple Interest\n");
    printf("3. Add two numbers\n");
    printf("4. Area of a Rectangle\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    while (o == 'y' || o == 'Y')
    {
        switch (choice)
        {
        case 1:
            printf("Enter the values of p, t and r: ");
            scanf("%f %f %f", &p, &t, &r);
            ci = p * pow(1 + r / 100, t) - p;
            printf("Compound Interest = %f \n", ci);
            break;
        case 2:
            printf("Enter the values of p, t and r: ");
            scanf("%f %f %f", &p, &t, &r);
            si = (p * t * r) / 100;
            printf("Simple Interest = %f \n", si);
            break;
        case 3:
            printf("Enter two numbers: ");
            scanf("%d %d", &a, &b);
            printf("Sum = %d \n", a + b);
            break;
        case 4:
            printf("Enter the length and width of the rectangle: ");
            scanf("%d %d", &a, &b);
            printf("Area = %d \n", a * b);
            break;
        case 5:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
        if (choice == 5)
            break;
        printf("\nDo you want to continue? (y/n): ");
        scanf(" %c", &o);

        if (o == 'y' || o == 'Y')

        {
            printf("\nMenu:\n");
            printf("1. Calculate Compound Interest\n");
            printf("2. Calculate Simple Interest\n");
            printf("3. Add two numbers\n");
            printf("4. Area of a Rectangle\n");
            printf("5. Exit\n");
            printf("Enter your choice: ");
            scanf("%d", &choice);
        }
    }

    return 0;
}