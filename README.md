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

### How to use this

Compile the C file into a `mymodule.so` library.

In python it is straight forward to use, you import the library
`import mymodule` and call the function `mymodule.dummy()`.

What else do we need to know. Really there are 2 things that seem
truly critical: how to return values to Python, how to take values
from Python.

There is more than that that you may eventually need to know: how to
exceptions, how to do complex initialization, how to call a Python
function from C, and how to manage memory coherently with Python, how
to put the modules in a package manager. But let's focus on the basic two.

## How to return values to Python

You can't return bits of C to Python. Anything you want to pass back
needs to be wrapped in a Python object structure. You can return any
valid `PythonObject*` And so you could construct them in any valid way
you want. But the easier way of doing this is to build them explicitly
with `Py_BuildValue`. There might be performance reasons to do
something else; but let's start easy.

You can see examples in `return/dummy.c` with calling codes in `return/test.py`.

`Py_BuildValue` works a bit like `printf`. It takes a format string
and then a list of values. (Note: The number of parameters "declared" in the
format string has to match the number of parameters passed or
undefined behavior will happen, aka some weird crash of some sort).

For instance basic returns will look like:
```
  long val = 12;
  return Py_BuildValue("l", val); //one integer
```

```
  return Py_BuildValue(""); //None
```

```
  char* str = "foobar";
  return Py_BuildValue("s", str); // a string
```

Note that the values get copied into the Python object and do not keep
pointers back to the C memory, so that string that will be visible to
Python is a copy of that string. In other words, Python will not keep
explicit references to the C memory, and the C side memory management
is up to the C code. So if the string was dynamically allocated it
needs to be freed.

```
  char* str = malloc(7);
  strcpy(str, "foobar");
  PyObject* obj = Py_BuildValue("s", str); // a string
  free(str);
  return obj;
```
