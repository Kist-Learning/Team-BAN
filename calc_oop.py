class calculator:
    def add(self,x,y):
        print(f"sum:{x+y}")
    def subs(self,x,y):
        print(f"sub:{x-y}")
    def div(self,x,y):
        print(f"div:{x/y}")

    def mul(self,x,y):
        print(f"mul :{x*y}")

obj = calculator()
obj.add(5,5)
obj.subs(10,5)
obj.div(10,2)
obj.mul(5,10)

