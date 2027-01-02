# # regex for email validation:
# import re
# email=input("Enter your email: ")
# pattern=r'^[a-zA-Z0-9._%+-]+@[a-zA-ZA-Z0-9.-]+\.[a-zA-Z]{2,}$'
# if re.match(pattern,email):
#     print("Valid email")
# else:
#     print("Invalid email")

# regex for password validation:
import re
password=input("Enter your password: ")
pattern=r'^(?=.*[a-z])(?=.*[A-Z])(?=.*\
d)(?=.*[@$!%*?&])[A-Za-z\d@$!%*?&]{8,}$'
if re.match(pattern,password):
    print("Valid password")
else:
    print("Invalid password")







