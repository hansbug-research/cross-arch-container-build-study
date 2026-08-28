from setuptools import setup, Extension
setup(
    name="fastsum",
    version="0.1.0",
    ext_modules=[Extension("_fastsum", ["src/_fastsum.c"], libraries=["z"])],
)
