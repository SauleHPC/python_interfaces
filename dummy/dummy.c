
#define PY_SSIZE_T_CLEAN
#include <Python.h>

#include <stdio.h>

static PyObject *
mymodule_dummy(PyObject *self, PyObject *args)
{
  long val = 0;

  printf ("in dummy call\n");
  
  return PyLong_FromLong(val);
}


//For initialization in stages
static PyModuleDef_Slot mymodule_module_slots[] = {
    {0, NULL} /* End of Array Mark */
};

//For exposing functions to the interpretor
static PyMethodDef mymodule_methods[] = {
    {"dummy",  mymodule_dummy, METH_VARARGS, "Dummy!"},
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
  printf("init call\n");
  return PyModuleDef_Init(&mymodule_module);
}

