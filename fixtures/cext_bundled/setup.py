from setuptools import setup, Extension
setup(name="extbundle", version="0.1.0",
      ext_modules=[Extension("_ext", ["src/_ext.c"],
                             libraries=["mycompute"],
                             library_dirs=["/opt/mylib"],
                             runtime_library_dirs=["/opt/mylib"])])
