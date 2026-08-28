#define PY_SSIZE_T_CLEAN
#include <Python.h>
extern long long mycompute_sum(long);
extern const char *mycompute_tag(void);
static PyObject *s(PyObject *m, PyObject *a){ long n; if(!PyArg_ParseTuple(a,"l",&n)) return NULL;
  return PyLong_FromLongLong(mycompute_sum(n)); }
static PyObject *t(PyObject *m, PyObject *x){ return PyUnicode_FromString(mycompute_tag()); }
static PyMethodDef M[]={{"s",s,METH_VARARGS,""},{"tag",t,METH_NOARGS,""},{NULL,NULL,0,NULL}};
static struct PyModuleDef mod={PyModuleDef_HEAD_INIT,"_ext",NULL,-1,M};
PyMODINIT_FUNC PyInit__ext(void){ return PyModule_Create(&mod); }
