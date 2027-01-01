
# ====== Welcome to Bookshop ======

while True:

    print("\n======= BOOKSHOP MANAGEMENT SYSTEM =======")
    print("1. Add a book")
    print("2. View all books")
    print("3. Search for a book")
    print("4. Delete a book")
    print("5. Update book price")
    print("6. Count total books")
    print("7. Exit")

    choice = int(input("\nEnter your choice: "))

    if choice == 1:

        with open("books.txt", "a") as f:
            title = input("Enter book title: ")
            author = input("Enter book author: ")
            price = float(input("Enter book price: "))

            f.write(f"{title},{author},{price}\n")

        print("Book added successfully!")

    elif choice == 2:

        try:
            with open("books.txt", "r") as f:
                books = f.readlines()

                if not books:
                    print("No books available.")

                for book in books:
                    title, author, price = book.strip().split(",")
                    print(f"Title: {title}, Author: {author}, Price: Rs.{price}")

        except FileNotFoundError:
            print("Book records not found.")

    elif choice == 3:

        search_title = input("Enter book title to search: ")
        found = False

        try:
            with open("books.txt", "r") as f:
                for book in f:
                    title, author, price = book.strip().split(",")

                    if title.lower() == search_title.lower():
                        print(f"Title: {title}")
                        print(f"Author: {author}")
                        print(f"Price: Rs.{price}")
                        found = True
                        break

            if not found:
                print("Book not found.")

        except FileNotFoundError:
            print("Book records not found.")

    elif choice == 4:

        delete_title = input("Enter book title to delete: ")
        found = False

        try:
            with open("books.txt", "r") as f:
                books = f.readlines()

            with open("books.txt", "w") as f:
                for book in books:
                    title, author, price = book.strip().split(",")

                    if title.lower() == delete_title.lower() and not found:
                        found = True
                        continue

                    f.write(book)

            if found:
                print("Book deleted successfully!")
            else:
                print("Book not found.")

        except FileNotFoundError:
            print("Book records not found.")

    elif choice == 5:

        update_title = input("Enter book title to update: ")
        found = False

        try:
            with open("books.txt", "r") as f:
                books = f.readlines()

            with open("books.txt", "w") as f:
                for book in books:
                    title, author, price = book.strip().split(",")

                    if title.lower() == update_title.lower() and not found:
                        new_price = float(input("Enter new price: "))
                        f.write(f"{title},{author},{new_price}\n")
                        found = True
                    else:
                        f.write(book)

            if found:
                print("Book price updated successfully!")
            else:
                print("Book not found.")

        except FileNotFoundError:
            print("Book records not found.")

    elif choice == 6:

        try:
            with open("books.txt", "r") as f:
                books = f.readlines()

            print("Total number of books:", len(books))

        except FileNotFoundError:
            print("No book records available.")

    elif choice == 7:

        print("Thank you for using Bookshop Management System!")
        break

    else:
        print("Invalid choice! Please select between 1 and 7.")
