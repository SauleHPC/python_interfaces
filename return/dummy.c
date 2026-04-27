
#define PY_SSIZE_T_CLEAN
#include <Python.h>

#include <stdio.h>

static PyObject *
mymodule_long(PyObject *self, PyObject *args)
{
  long val = 12;
  return Py_BuildValue("l", val); //one integer
}

static PyObject *
mymodule_none(PyObject *self, PyObject *args)
{
  return Py_BuildValue(""); // None
}

static PyObject *
mymodule_str(PyObject *self, PyObject *args)
{
  char* str = "foobar";
  return Py_BuildValue("s", str); // a string
}

static PyObject *
mymodule_str_alloced(PyObject *self, PyObject *args)
{
  char* str = malloc(7);
  strcpy(str, "foobar");
  PyObject* obj = Py_BuildValue("s", str); // a string
  free(str);
  return obj;
}

static PyObject *
mymodule_tuple(PyObject *self, PyObject *args)
{
  long val = 12;
  long val2 = 24;
  return Py_BuildValue("(l,l)", val, val2); 
}

static PyObject *
mymodule_list(PyObject *self, PyObject *args)
{
  long val = 12;
  long val2 = 24;
  char* str = "foobar";
  return Py_BuildValue("[l,l,s]", val, val2, str); 
}

static PyObject *
mymodule_dict(PyObject *self, PyObject *args)
{
  long val = 12;
  long val2 = 24;
  char* str = "foo";
  char* str2 = "bar";
  return Py_BuildValue("{s:l,s:l}", str, val, str2, val2); 
}

static PyObject *
mymodule_dict_nested(PyObject *self, PyObject *args)
{
  long val = 12;
  long val2 = 24;
  char* str = "foo";
  char* str2 = "bar";
  char* str3 = "fubr";
  
  return Py_BuildValue("{s:l,s:{s:l}}", str, val, str2, str3, val2); 
}

static PyObject *
mymodule_longlist(PyObject *self, PyObject *args)
{
  PyObject* l;

  l = PyList_New(0);

  for (int i=0; i<20; ++i) {
    PyList_Append(l, Py_BuildValue("l", i));
  }
  
  return l;
}


//For initialization in stages
static PyModuleDef_Slot mymodule_module_slots[] = {
    {0, NULL} /* End of Array Mark */
};

//For exposing functions to the interpretor
static PyMethodDef mymodule_methods[] = {
    {"long",  mymodule_long, METH_VARARGS, "long!"},
    {"none",  mymodule_none, METH_VARARGS, "none!"},
    {"str",  mymodule_str, METH_VARARGS, "str!"},
    {"stralloced",  mymodule_str_alloced, METH_VARARGS, "str with alloc!"},
    {"tuple",  mymodule_tuple, METH_VARARGS, "tuple"},
    {"list",  mymodule_list, METH_VARARGS, "list"},
    {"dict",  mymodule_dict, METH_VARARGS, "dict"},
    {"dictnested",  mymodule_dict_nested, METH_VARARGS, "dictnested"},
    {"longlist",  mymodule_longlist, METH_VARARGS, "longlist"},
    {NULL, NULL, 0, NULL}        /* End of Array Mark */
};

static struct PyModuleDef mymodule_module = {
    .m_base = PyModuleDef_HEAD_INIT, /*inheritance in C */
    .m_name = "mymodule",
    .m_size = 0,  // non-negative
    .m_methods = mymodule_methods,
    .m_slots = mymodule_module_slots,
};

PyMODINIT_FUNC
PyInit_mymodule(void)
{
  return PyModuleDef_Init(&mymodule_module);
}

