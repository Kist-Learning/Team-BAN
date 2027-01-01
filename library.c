
#include <stdio.h>

int main()
{
    int id[100], choice, count = 0;
    char title[100][50], author[100][50];
    int i, j, searchID, found;

    while (1)
    {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Delete Book\n");
        printf("5. Update Book Details\n");
        printf("6. Count Total Books\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            if (count >= 100)
            {
                printf("Library is full!\n");
                continue;
            }

            printf("Enter Book ID: ");
            scanf("%d", &id[count]);

            found = 0;

            for (i = 0; i < count; i++)
            {
                if (id[i] == id[count])
                    found = 1;
            }

            if (found)
            {
                printf("Book ID already exists!\n");
                continue;
            }

            printf("Enter Book Title: ");
            scanf(" %49[^\n]", title[count]);

            printf("Enter Author: ");
            scanf(" %49[^\n]", author[count]);

            count++;
            printf("Book added successfully!\n");
        }

        else if (choice == 2)
        {
            if (count == 0)
                printf("No books available!\n");

            for (i = 0; i < count; i++)
            {
                printf("\nID: %d\n", id[i]);
                printf("Title: %s\n", title[i]);
                printf("Author: %s\n", author[i]);
            }
        }

        else if (choice == 3)
        {
            printf("Enter Book ID to search: ");
            scanf("%d", &searchID);

            found = 0;

            for (i = 0; i < count; i++)
            {
                if (id[i] == searchID)
                {
                    printf("\nBook Found!\n");
                    printf("ID: %d\n", id[i]);
                    printf("Title: %s\n", title[i]);
                    printf("Author: %s\n", author[i]);
                    found = 1;
                    break;
                }
            }

            if (!found)
                printf("Book not found!\n");
        }

        else if (choice == 4)
        {
            printf("Enter Book ID to delete: ");
            scanf("%d", &searchID);

            found = 0;

            for (i = 0; i < count; i++)
            {
                if (id[i] == searchID)
                {
                    for (j = i; j < count - 1; j++)
                    {
                        id[j] = id[j + 1];

                        for (int k = 0; k < 50; k++)
                        {
                            title[j][k] = title[j + 1][k];
                            author[j][k] = author[j + 1][k];
                        }
                    }

                    count--;
                    found = 1;
                    printf("Book deleted successfully!\n");
                    break;
                }
            }

            if (!found)
                printf("Book not found!\n");
        }

        else if (choice == 5)
        {
            printf("Enter Book ID to update: ");
            scanf("%d", &searchID);

            found = 0;

            for (i = 0; i < count; i++)
            {
                if (id[i] == searchID)
                {
                    printf("Enter New Title: ");
                    scanf(" %49[^\n]", title[i]);

                    printf("Enter New Author: ");
                    scanf(" %49[^\n]", author[i]);

                    found = 1;
                    printf("Book updated successfully!\n");
                    break;
                }
            }

            if (!found)
                printf("Book not found!\n");
        }

        else if (choice == 6)
        {
            printf("Total books: %d\n", count);
        }

        else if (choice == 7)
        {
            printf("Thank you!\n");
            break;
        }

        else
        {
            printf("Invalid choice!\n");
        }
    }

    return 0;
}

