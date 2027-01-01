# print(======Welcome to Bookshop=======)
print("1. Add a book")
print("2. View all books")
print("3. Search for a book")

choice=int(input("Enter your choice: "))
if choice==1:
    with open("books.txt","a") as f:
        title=input("Enter book title: ")
        author=input("Enter book author: ")
        price=float(input("Enter book price: "))
        f.write(f"{title},{author},{price}\n")
elif choice==2:
    with open("books.txt","r") as f:
        books=f.readlines()
        for book in books:
            title,author,price=book.strip().split(",")
            print(f"Title: {title}, Author: {author}, Price: {price}")

elif choice==3:
    search_title=input("Enter the title of the book to search: ")
    with open("books.txt","r") as f:
        books=f.readlines()
        found=False
        for book in books:
            title,author,price=book.strip().split(",")
            if title.lower()==search_title.lower():
                print(f"Title: {title}, Author: {author}, Price: {price}")
                found=True
                break
        if not found:
            print("Book not found.")