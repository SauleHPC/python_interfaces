
#define PY_SSIZE_T_CLEAN
#include <Python.h>

#include <stdio.h>

static PyObject *
mymodule_getint(PyObject *self, PyObject *args)
{
  long err = 0; //0 for OK, 1 for not OK

  int myint = -1;
  int reterr = PyArg_ParseTuple(args, "i", &myint);
  if (!reterr)
    err = -1;

  if (reterr)
    printf ("%d\n", myint);
  
  return PyLong_FromLong(err);
}

static PyObject *
mymodule_gettwo(PyObject *self, PyObject *args)
{
  long err = 0; //0 for OK, 1 for not OK

  int myint = -1;
  double mydouble = -1;
  int reterr = PyArg_ParseTuple(args, "id", &myint, &mydouble);
  if (!reterr)
    err = -1;

  if (reterr)
    printf ("%d %f\n", myint, mydouble);
  
  return PyLong_FromLong(err);
}

static PyObject *
mymodule_getstr(PyObject *self, PyObject *args)
{
  long err = 0; //0 for OK, 1 for not OK

  char* mystr;
  int reterr = PyArg_ParseTuple(args, "s", &mystr);
  if (!reterr)
    err = -1;

  if (reterr)
    printf ("%s\n", mystr);
  
  return PyLong_FromLong(err);
}

static PyObject *
mymodule_getdict(PyObject *self, PyObject *args)
{
  long err = 0; //0 for OK, 1 for not OK

  PyObject* mydict;
  int reterr = PyArg_ParseTuple(args, "O", &mydict);
  if (!reterr)
    err = 1;
  if (reterr) {
    if (PyDict_Check(mydict)) {
      if (PyDict_ContainsString(mydict, "bar")) {
	PyObject* val = PyDict_GetItemString(mydict, "bar");
	if (PyLong_Check(val)) {
	  int ival = PyLong_AsInt(val);
	  printf ("%d\n", ival);
	}
	else {
	  err = 1;
	}
      }
      else {
	err = 1;
      }      
    }
    else {
      err = 1;
    }

  }
  
  return PyLong_FromLong(err);
}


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


//For initialization in stages
static PyModuleDef_Slot mymodule_module_slots[] = {
    {0, NULL} /* End of Array Mark */
};

//For exposing functions to the interpretor
static PyMethodDef mymodule_methods[] = {
    {"getint",  mymodule_getint, METH_VARARGS, "getint"},
    {"gettwo",  mymodule_gettwo, METH_VARARGS, "gettwo"},
    {"getstr",  mymodule_getstr, METH_VARARGS, "getstr"},
    {"getdict",  mymodule_getdict, METH_VARARGS, "getdict"},
    {"getkeywords",  (PyCFunction)(void(*)(void))mymodule_getkeywords, METH_VARARGS|METH_KEYWORDS, "getkeywords"},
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

