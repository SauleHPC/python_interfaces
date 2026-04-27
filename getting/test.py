import mymodule

try:
    a = mymodule.getint()

    print (type(a))
    print (a)
except:
    pass

a = mymodule.getint(1)

print (type(a))
print (a)

a = mymodule.gettwo(1, 2.0)

print (type(a))
print (a)


a = mymodule.getstr("bar")

print (type(a))
print (a)

a = mymodule.getdict({"bar": 12})

print (type(a))
print (a)


a = mymodule.getkeywords(val=12, strin="bar")

print (type(a))
print (a)


