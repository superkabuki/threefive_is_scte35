#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include <stdint.h>


static PyObject* method_mk_pts(PyObject* self, PyObject* args) {
    Py_buffer view;

    if (!PyArg_ParseTuple(args, "y*", &view)) {
        return NULL;
    }


    if (view.len < 14) {
        PyBuffer_Release(&view);
        PyErr_SetString(PyExc_ValueError, "Payload must be at least 14 bytes long");
        return NULL;
    }

    // Cast the raw buffer to unsigned bytes
    const uint8_t *payload = (const uint8_t *)view.buf;

    uint64_t a = (uint64_t)(payload[9] & 14) << 29;
    uint64_t b = (uint64_t)payload[10] << 22;
    uint64_t c = (uint64_t)(payload[11] >> 1) << 15;
    uint64_t d = (uint64_t)payload[12] << 7;
    uint64_t e = (uint64_t)payload[13] >> 1;
    uint64_t pts = a + b + c + d + e;

    // Release the buffer lock
    PyBuffer_Release(&view);

    return PyLong_FromUnsignedLongLong(pts);
}

// Map Python method names to the C functions
static PyMethodDef amodMethods[] = {
    {"mk_pts", method_mk_pts, METH_VARARGS, "Calculate 33-bit PTS from a payload buffer."},
    {NULL, NULL, 0, NULL} // Sentinel
};

static struct PyModuleDef amod = {
    PyModuleDef_HEAD_INIT,
    "amod",       // Module name
    "MPEG-TS utility extension", // Module documentation
    -1,               // Size of per-interpreter state
    amodMethods
};

PyMODINIT_FUNC PyInit_amod(void) {
    return PyModule_Create(&amod);
}
