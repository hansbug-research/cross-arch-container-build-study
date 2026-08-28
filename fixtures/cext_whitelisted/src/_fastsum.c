#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include <zlib.h>

static PyObject *fastsum(PyObject *self, PyObject *args) {
    long n;
    if (!PyArg_ParseTuple(args, "l", &n)) return NULL;
    long long acc = 0;
    for (long i = 1; i <= n; i++) acc += i;
    return PyLong_FromLongLong(acc);
}

static PyObject *zlib_ver(PyObject *self, PyObject *Py_UNUSED(ignored)) {
    /* forces a real DT_NEEDED on libz.so.1 so auditwheel has to bundle it */
    return PyUnicode_FromFormat("zlib=%s crc32=%u", zlibVersion(),
                                (unsigned)crc32(0L, (const Bytef *)"abc", 3));
}

static PyMethodDef M[] = {
    {"fastsum", fastsum, METH_VARARGS, "sum 1..n"},
    {"zlib_ver", zlib_ver, METH_NOARGS, "zlib version"},
    {NULL, NULL, 0, NULL}
};
static struct PyModuleDef mod = {PyModuleDef_HEAD_INIT, "_fastsum", NULL, -1, M};
PyMODINIT_FUNC PyInit__fastsum(void) { return PyModule_Create(&mod); }
