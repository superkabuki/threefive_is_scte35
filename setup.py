from setuptools import setup, Extension

# Define the C extension module details
my_extension = Extension(
    name="threefive.amod",
    sources=["threefive/amod.c"]
)

# Run the setup setup process
setup(
    name="threefive.amod",
    version="1.1",
    description="a C module",
    ext_modules=[my_extension]
)
