from setuptools import setup, Extension

sensor_module = Extension(
    "sensor_module", sources=["3_sensor_module.c"], extra_compile_args=["-std=c99"]
)

setup(
    name="sensor_module",
    version="1.0",
    description="IoT Sensor simulation module",
    ext_modules=[sensor_module],
    python_requires=">=3.6",
)
