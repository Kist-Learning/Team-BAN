import tkinter as tk

app=tk.Tk()
app.title("this is my gui application")

app.geometry("400x300")

ulabel = tk.Label(app,text="Enter your name:")
ulabel.pack()

username=tk.Entry(app)
username.pack()
def post_name():
    print(f"Hello {username.get()}!")

button=tk.Button(app,text="Submit",command=post_name)
button.pack()
app.mainloop()

