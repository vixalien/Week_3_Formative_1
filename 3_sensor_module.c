#define PY_SSIZE_T_CLEAN
#include <Python.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    float temperature;
    float humidity;
    float battery_level;
} SensorData;

static SensorData simulate_sensor_reading(void) {
    SensorData data;
    
    data.temperature = 20.0 + (rand() % 100) / 10.0;
    data.humidity = 30.0 + (rand() % 500) / 10.0;
    data.battery_level = 50.0 + (rand() % 500) / 10.0;
    
    return data;
}

static PyObject* get_sensor_data(PyObject* self, PyObject* args) {
    SensorData data = simulate_sensor_reading();
    
    return Py_BuildValue("{s:f,s:f,s:f}",
                         "temperature", data.temperature,
                         "humidity", data.humidity,
                         "battery_level", data.battery_level);
}

static PyObject* simulate_sensors(PyObject* self, PyObject* args) {
    int duration = 30;
    int interval = 2;
    
    if (!PyArg_ParseTuple(args, "|ii", &duration, &interval)) {
        return NULL;
    }
    
    PyObject* readings_list = PyList_New(0);
    if (!readings_list) {
        return NULL;
    }
    
    int num_readings = duration / interval;
    
    for (int i = 0; i < num_readings; i++) {
        SensorData data = simulate_sensor_reading();
        
        PyObject* reading = Py_BuildValue("{s:i,s:f,s:f,s:f}",
                                          "timestamp", i * interval,
                                          "temperature", data.temperature,
                                          "humidity", data.humidity,
                                          "battery_level", data.battery_level);
        
        if (!reading) {
            Py_DECREF(readings_list);
            return NULL;
        }
        
        PyList_Append(readings_list, reading);
        Py_DECREF(reading);
    }
    
    return readings_list;
}

static PyMethodDef SensorMethods[] = {
    {"get_sensor_data", get_sensor_data, METH_NOARGS,
     "Get current sensor reading (temperature, humidity, battery_level)"},
    {"simulate_sensors", simulate_sensors, METH_VARARGS,
     "Simulate sensor readings over time. Args: duration(30s), interval(2s)"},
    {NULL, NULL, 0, NULL}
};

static struct PyModuleDef sensormodule = {
    PyModuleDef_HEAD_INIT,
    "sensor_module",
    "IoT Sensor simulation module",
    -1,
    SensorMethods
};

PyMODINIT_FUNC PyInit_sensor_module(void) {
    srand(time(NULL));
    return PyModule_Create(&sensormodule);
}
