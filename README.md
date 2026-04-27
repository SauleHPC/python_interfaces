# How to C modules in Python


Core documentation is in https://docs.python.org/3/extending/extending.html

It is quite poorly written.
So I'll break it down.

## Basics

There is a basic version of a C module in `dummy/` with test code.

### A library

In most cases, a python module is a library file for your OS. So it is
a `.so` file in linux or a `.dll` in windows. That file needs to have
the exact name of your module: so `mymodule.so` not `libmymodule.so`.

You build it the way you build libraries for your OS typically. Check
documentation on that if you need. But typically in linux it means you
compile object files with `-fPIC` and you link with `-shared`.

Here I'll explain how to write that library in C. If you write it in
C++, beware of C++ name mangling. and in many cases you want to use
the `extern "C"` construct.

That library file must be visible to the python interpretor. So
probably part of `PYTHONPATH`.

### Initialization

When the library gets loaded, it will execute first function
`PyMODINIT_FUNC PyInit_THENAMEOFYOURMODULE(void)`.

Because the library will need some functions defined by python, you'll
need to include the header file with 
```C
#define PY_SSIZE_T_CLEAN
#include <Python.h>
``` 
(And you might need to point your compiler to right Python header
for YOUR interpretor by passing something like
`-I/usr/include/python3.13`)

That function has to return a `PyObject*` which describe the module to
python. Basically, it will contain a list of all the functions that
the module exposes. Look at the code in `dummy/dummy.c`. The
initialization function just calls (and returns the output of)
`PyModuleDef_Init` and passes it a statically allocated `struct PyModuleDef`.
It contains the name of the module in `.m_name` and the list of
functions exposed to the interpretor in `.m_methods`. Ignore the rest for now.

`.m_methods` is simply an array of functions. It is NULL terminated
for Python to now when to stop reading it. Each entry in the array is
the description of one function: `{"dummy",  mymodule_dummy, METH_VARARGS, "Dummy!"}`.
The values are, in order, the python name of the function, the
function pointer to the C function to invoke, the description of the
parameters to that function, the documentation of that function.

So here we have a Python function called `dummy` which you will be
able to execute in python with `mymodule.dummy()`. When executing that
function in Python, the interpretor will execute the C function
`mymodule_dummy`, it expect python varargs as parameters. And if you
call `help(mymodule.dummy)` you will get the last string as
documentation.

The function itself doesn't do much, it returns a python integer `0`
and prints a message.

### how to use this

Compile the C file into a `mymodule.so` library.

In python it is straight forward to use, you import the library
`import mymodule` and call the function `mymodule.dummy()`.


