# Example

A minimal OpenSn application, to use as a blueprint. It follows
[Developing Applications](https://open-sn.github.io/opensn/devguide/applications.html):
one binding function provides both a Python module and a console application.

The application adds one C++ class, `BlockVolume`. It takes a mesh from
`pyopensn.mesh`, and `Compute(block_id)` returns the total volume of the cells
with that block ID. Each rank sums the volumes of its own cells, and the ranks
add their sums, so every rank calls `Compute`, as it calls the functions of
`pyopensn`.

```python
from opensn_example import BlockVolume

volume = BlockVolume(mesh=grid).Compute(block_id=1)
```

The input is the same with the console application and with the Python module.

- `src/block_volume.h`, `src/block_volume.cc`: the C++ class
  `example::BlockVolume`.
- `src/example.h`, `src/example.cc`: `WrapExample` binds the class. It follows
  OpenSn's binding conventions: the class is held by `std::shared_ptr`, and
  every docstring is in NumPy format.
- `src/module.cc`: the Python module `opensn_example`. It imports `pyopensn`,
  which initializes PETSc and registers the OpenSn classes, such as the mesh,
  and binds `WrapExample`.
- `src/main.cc`: the console application `example_app_exec`. It registers
  `opensn_example` as a built-in module, as the console registers `pyopensn`,
  and its `main` returns `RunConsole`, which starts and stops Python, MPI, the
  GPU, and PETSc as `opensn` does.
- `test/`: a regression test for OpenSn's `test/run_tests`, which checks the
  exact block areas of a 2D mesh on 2 ranks.

## Build

Build against an installed OpenSn, with the compiler, MPI, and Python that
built it. The Python module also needs an OpenSn built with
`-DOPENSN_WITH_PYTHON_MODULE=ON`, whose `cmake --install` installs `pyopensn`
in `<OpenSn install prefix>/<libdir>/pythonX.Y/site-packages`, where `<libdir>`
is usually `lib` or `lib64`. CMake reports that directory as
`OpenSn_PYTHON_DIR`. Use that `pyopensn`, not one that pip
installed, so that the module and `pyopensn` load the same `libopensn`.

```shell
cmake -S . -B build -DCMAKE_PREFIX_PATH=<OpenSn install prefix>
cmake --build build
```

## Run

With the console application:

```shell
mpiexec -n 2 build/example_app_exec -i test/block_volumes.py
```

With the Python module:

```shell
export PYTHONPATH=<OpenSn_PYTHON_DIR>:build${PYTHONPATH:+:$PYTHONPATH}
mpiexec -n 2 python3 test/block_volumes.py
```

An input must not be named `opensn_example.py`, or it would import itself
instead of the module.

## Test

Run the test with OpenSn's regression runner, from an OpenSn source tree:

```shell
<OpenSn source>/test/run_tests --exe build/example_app_exec -d test
export PYTHONPATH=<OpenSn_PYTHON_DIR>:build${PYTHONPATH:+:$PYTHONPATH}
<OpenSn source>/test/run_tests --engine=module --exe build/example_app_exec -d test
```

The runner requires `--exe` with `--engine=module` too, although it runs the
inputs with Python.
