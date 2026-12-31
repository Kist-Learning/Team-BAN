
#include <stdio.h>
#include <math.h>

int main()
{
    int num, i, remainder, result = 0, n = 0;

    printf("Enter an integer: ");
    scanf("%d", &num);

    // Calculate the number of digits
    for (i = num; i != 0; i /= 10)
    {
        n++;
    }

    // Calculate the sum of nth powers of digits
    for (i = num; i != 0; i /= 10)
    {
        remainder = i % 10;
        result += pow(remainder, n);
    }

    // Check Armstrong number
    if (result == num)
        printf("%d is an Armstrong number.", num);
    else
        printf("%d is not an Armstrong number.", num);

    return 0;
}
