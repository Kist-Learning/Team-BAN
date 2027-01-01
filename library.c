
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book
{
    int id;
    char title[100];
    char author[100];
    int totalCopies;
    int availableCopies;
};

// Function to read an integer safely
int readInt(char message[])
{
    char input[100];
    int value;

    while (1)
    {
        printf("%s", message);
        if (fgets(input, sizeof(input), stdin) != NULL &&
            sscanf(input, "%d", &value) == 1)
        {
            return value;
        }

        printf("Invalid input! Enter a number.\n");
    }
}

// Function to read text
void readText(char message[], char text[], int size)
{
    printf("%s", message);
    fgets(text, size, stdin);
    text[strcspn(text, "\n")] = '\0';
}

// Check whether a book ID exists
int bookExists(int id)
{
    struct Book b;
    FILE *fp = fopen("books.dat", "rb");

    if (fp == NULL)
        return 0;

    while (fread(&b, sizeof(b), 1, fp) == 1)
    {
        if (b.id == id)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// Add a new book
void addBook()
{
    struct Book b;

    b.id = readInt("Enter Book ID: ");

    if (b.id <= 0 || bookExists(b.id))
    {
        printf("Invalid or duplicate Book ID!\n");
        return;
    }

    readText("Enter Book Title: ", b.title, sizeof(b.title));
    readText("Enter Author Name: ", b.author, sizeof(b.author));

    b.totalCopies = readInt("Enter Total Copies: ");

    if (b.totalCopies <= 0)
    {
        printf("Invalid number of copies!\n");
        return;
    }

    b.availableCopies = b.totalCopies;

    FILE *fp = fopen("books.dat", "ab");

    if (fp == NULL)
    {
        printf("Unable to open file!\n");
        return;
    }

    fwrite(&b, sizeof(b), 1, fp);
    fclose(fp);

    printf("Book added successfully!\n");
}

// Display all books
void displayBooks()
{
    struct Book b;
    int count = 0;

    FILE *fp = fopen("books.dat", "rb");

    if (fp == NULL)
    {
        printf("No book records available!\n");
        return;
    }

    printf("\n========== BOOK RECORDS ==========\n");

    while (fread(&b, sizeof(b), 1, fp) == 1)
    {
        printf("\nBook ID: %d\n", b.id);
        printf("Title: %s\n", b.title);
        printf("Author: %s\n", b.author);
        printf("Total Copies: %d\n", b.totalCopies);
        printf("Available Copies: %d\n", b.availableCopies);

        count++;
    }

    printf("\nTotal Book Titles: %d\n", count);

    fclose(fp);
}

// Search for a book
void searchBook()
{
    struct Book b;
    int id, found = 0;

    id = readInt("Enter Book ID to search: ");

    FILE *fp = fopen("books.dat", "rb");

    if (fp == NULL)
    {
        printf("No book records available!\n");
        return;
    }

    while (fread(&b, sizeof(b), 1, fp) == 1)
    {
        if (b.id == id)
        {
            printf("\nBook Found!\n");
            printf("Title: %s\n", b.title);
            printf("Author: %s\n", b.author);
            printf("Available Copies: %d\n", b.availableCopies);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Book not found!\n");

    fclose(fp);
}

// Update book information
void updateBook()
{
    struct Book b;
    int id, found = 0, newCopies, issuedCopies;

    id = readInt("Enter Book ID to update: ");

    FILE *fp = fopen("books.dat", "rb");

    if (fp == NULL)
    {
        printf("No book records available!\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");

    if (temp == NULL)
    {
        fclose(fp);
        printf("File error!\n");
        return;
    }

    while (fread(&b, sizeof(b), 1, fp) == 1)
    {
        if (b.id == id)
        {
            found = 1;

            issuedCopies = b.totalCopies - b.availableCopies;

            readText("Enter New Title: ", b.title, sizeof(b.title));
            readText("Enter New Author: ", b.author, sizeof(b.author));

            newCopies = readInt("Enter New Total Copies: ");

            if (newCopies < issuedCopies || newCopies <= 0)
            {
                printf("Invalid copies! Some books are currently issued.\n");
            }
            else
            {
                b.totalCopies = newCopies;
                b.availableCopies = newCopies - issuedCopies;
            }
        }

        fwrite(&b, sizeof(b), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("books.dat");
    rename("temp.dat", "books.dat");

    if (found)
        printf("Book update processed successfully!\n");
    else
        printf("Book not found!\n");
}

// Delete a book
void deleteBook()
{
    struct Book b;
    int id, found = 0;

    id = readInt("Enter Book ID to delete: ");

    FILE *fp = fopen("books.dat", "rb");

    if (fp == NULL)
    {
        printf("No book records available!\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");

    if (temp == NULL)
    {
        fclose(fp);
        printf("File error!\n");
        return;
    }

    while (fread(&b, sizeof(b), 1, fp) == 1)
    {
        if (b.id == id)
        {
            found = 1;

            if (b.availableCopies != b.totalCopies)
            {
                printf("Cannot delete! Some copies are issued.\n");
                fwrite(&b, sizeof(b), 1, temp);
            }
        }
        else
        {
            fwrite(&b, sizeof(b), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("books.dat");
    rename("temp.dat", "books.dat");

    if (!found)
        printf("Book not found!\n");
    else
        printf("Book deleted successfully, if all copies were available.\n");
}

// Issue a book
void issueBook()
{
    struct Book b;
    int id, found = 0;

    id = readInt("Enter Book ID to issue: ");

    FILE *fp = fopen("books.dat", "rb");

    if (fp == NULL)
    {
        printf("No book records available!\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");

    if (temp == NULL)
    {
        fclose(fp);
        printf("File error!\n");
        return;
    }

    while (fread(&b, sizeof(b), 1, fp) == 1)
    {
        if (b.id == id)
        {
            found = 1;

            if (b.availableCopies > 0)
            {
                b.availableCopies--;
                printf("Book issued successfully!\n");
            }
            else
            {
                printf("Book is currently unavailable!\n");
            }
        }

        fwrite(&b, sizeof(b), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("books.dat");
    rename("temp.dat", "books.dat");

    if (!found)
        printf("Book not found!\n");
}

// Return a book
void returnBook()
{
    struct Book b;
    int id, found = 0;

    id = readInt("Enter Book ID to return: ");

    FILE *fp = fopen("books.dat", "rb");

    if (fp == NULL)
    {
        printf("No book records available!\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");

    if (temp == NULL)
    {
        fclose(fp);
        printf("File error!\n");
        return;
    }

    while (fread(&b, sizeof(b), 1, fp) == 1)
    {
        if (b.id == id)
        {
            found = 1;

            if (b.availableCopies < b.totalCopies)
            {
                b.availableCopies++;
                printf("Book returned successfully!\n");
            }
            else
            {
                printf("No issued copies of this book!\n");
            }
        }

        fwrite(&b, sizeof(b), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove("books.dat");
    rename("temp.dat", "books.dat");

    if (!found)
        printf("Book not found!\n");
}

// Count book titles
void countBooks()
{
    struct Book b;
    int count = 0;
    int totalCopies = 0;

    FILE *fp = fopen("books.dat", "rb");

    if (fp == NULL)
    {
        printf("No book records available!\n");
        return;
    }

    while (fread(&b, sizeof(b), 1, fp) == 1)
    {
        count++;
        totalCopies += b.totalCopies;
    }

    printf("\nTotal Book Titles: %d\n", count);
    printf("Total Physical Copies: %d\n", totalCopies);

    fclose(fp);
}

// Main function
int main()
{
    int choice;

    while (1)
    {
        printf("\n====================================\n");
        printf("     LIBRARY MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Add Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book\n");
        printf("4. Update Book\n");
        printf("5. Delete Book\n");
        printf("6. Issue Book\n");
        printf("7. Return Book\n");
        printf("8. Count Books\n");
        printf("9. Exit\n");

        printf("====================================\n");

        choice = readInt("Enter your choice: ");

        switch (choice)
        {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                updateBook();
                break;

            case 5:
                deleteBook();
                break;

            case 6:
                issueBook();
                break;

            case 7:
                returnBook();
                break;

            case 8:
                countBooks();
                break;

            case 9:
                printf("Thank you for using Library Management System!\n");
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}


