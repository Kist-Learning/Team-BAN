#include <stdio.h>

int main()
{
    int n = 0;
    printf("Enter the number of elements: ");
    scanf("%d", &n);
    int num[n], i = 0, j = 0, temp = 0;
    for (i = 0; i < n; i++)
    {
        printf("Enter number %d: ", i + 1);
        scanf("%d", &num[i]);
    }
    for (i = 0; i < n; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (num[i] > num[j])
            {
                temp = num[i];
                num[i] = num[j];
                num[j] = temp;
            }
        }
    }
    printf("Numbers in ascending order: ");
    for (i = 0; i < n; i++)
    {
        printf("%d ", num[i]);
    }
}