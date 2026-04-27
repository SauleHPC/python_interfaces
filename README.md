# How to: C modules in Python


Core documentation is in https://docs.python.org/3/extending/extending.html

This might be useful too: https://docs.python.org/3/c-api/index.html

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

### Basic types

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

### Complex types

You can also do tuples:
```
  long val = 12;
  long val2 = 24;
  return Py_BuildValue("(l,l)", val, val2); 
```

lists:
```
  long val = 12;
  long val2 = 24;
  char* str = "foobar";
  return Py_BuildValue("[l,l,s]", val, val2, str); 
```


dictionaries:
```
  long val = 12;
  long val2 = 24;
  char* str = "foo";
  char* str2 = "bar";
  return Py_BuildValue("{s:l,s:l}", str, val, str2, val2); 
```

All of these support nesting, so for instance:
```
  long val = 12;
  long val2 = 24;
  char* str = "foo";
  char* str2 = "bar";
  char* str3 = "fubr";
  
  return Py_BuildValue("{s:l,s:{s:l}}", str, val, str2, str3, val2); 
```

### Python Objects

`Py_BuildValue` should build most of what you need. But there are
still many structures that you can't create from `Py_BuildValue`. It
can't let you build arbitrary Python objects.

But even for list and dictionaries, you might need to build them
explicitely. The most common case is that you need to return a list
but its length is not static. So you can't format the string and the
function call because you don't know how many parameters there are.

To solve this, you can build a list directly from the C
interface. Then you can call append on it to format whatever you
need. For instance:

```
  PyObject* l;

  l = PyList_New(0);

  for (int i=0; i<20; ++i) {
    PyList_Append(l, Py_BuildValue("l", i));
  }
  
  return l;
```

The documentation of these PyList object is [here](https://docs.python.org/3/c-api/list.html) but you will find documentation for many of Python concrete type is [here](https://docs.python.org/3/c-api/concrete.html).


## Taking parameters

The parameters to functions in Python can be passsed in two different
ways. They can be positional parameters, or keyword arguments. And
because of that, there are two main functions to retrieve those: the
one to parse positional argumnets, one to parse positional arguments
and keyword arguments.

### Positional arguments

You parse positional arguments with function `PyArg_ParseTuple()` which
works a bit like `sscanf()`. It takes the `args` object, a format
string, and pointers to the variables to set.

Taking a single `int` as a parameter:
```
  int myint = -1;
  PyArg_ParseTuple(args, "i", &myint);
```

Note that `PyArg_ParseTuple()` will set exceptions in cases where the
passed parameters do not match the expected format. It also returns
`true` on success and `false` otherwise so that the C code can know
whether the function worked or not. 

You can take multiple arguments like that:
```
  int myint = -1;
  double mydouble = -1;
  int reterr = PyArg_ParseTuple(args, "id", &myint, &mydouble);
```

You can take strings as well, in which case you will get a pointer to
the internal python buffer. Feel free to copy it if needed.

```
  char* mystr;
  int reterr = PyArg_ParseTuple(args, "s", &mystr);
```

### Complex objects

If you need to get other kinds of objet, you will get them as a
`PyObject*` and work from there. For instance, if you expect a dict
that has key "bar" which is an integer. Note that you need to confirm
that it is a dict that you received and check that it has the right
key and that the value therein is an integer:

```

  PyObject* mydict;
  int reterr = PyArg_ParseTuple(args, "O", &mydict);
  if (reterr) {
    if (PyDict_Check(mydict)) {
      if (PyDict_ContainsString(mydict, "bar")) {
        PyObject* val = PyDict_GetItemString(mydict, "bar");
		if (PyLong_Check(val)) {
		  int ival = PyLong_AsInt(val);
		  printf ("%d\n", ival);
	    }
	  }
    }
  }
```

### Keyword arguments

You take kwargs by accepting both kwargs and positional. Use
`PyArg_ParseTupleAndKeywords()` to parse it. The syntax parses the
positional arguments first and the kwargs next. The function you write
takes 3 parameters and need to be defined differently in the module
methods. Check out the example for details, but it looks like:

```
static PyObject *
mymodule_getkeywords(PyObject *self, PyObject *args, PyObject *keywds)
{
  long err = 0; //0 for OK, 1 for not OK

  int myint = -1;
  char* mystr;

  char* thekwargs[] = {"val", "strin", NULL};
  int reterr = PyArg_ParseTupleAndKeywords(args, keywds, "is", thekwargs, &myint, &mystr);
  if (!reterr)
    err = -1;

  if (reterr)
    printf ("%d %s\n", myint, mystr);
  
  return PyLong_FromLong(err);
}

///...
    {"getkeywords",  (PyCFunction)(void(*)(void))mymodule_getkeywords, METH_VARARGS|METH_KEYWORDS, "getkeywords"},
///...
```



### Variants

There are other variants that can be used to reduce the boiler plate a
little bit. for instance, there is special syntax for functions that
take no arguments, or functions that take exactly one. One can have
the function receive a C-array of `PyObject*`.
