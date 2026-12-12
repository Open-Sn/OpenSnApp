// SPDX-FileCopyrightText: 2026 The OpenSn Authors <https://open-sn.github.io/opensn/>
// SPDX-License-Identifier: MIT

#include "example.h"
#include "python/lib/py_app.h"
#include "python/lib/run_console.h"
#include <pybind11/embed.h>

// The console provides opensn_example as a built-in module, with the same name and classes as the
// Python module, as it provides pyopensn. Inputs then import them the same way with both. The
// module is registered before main, so before RunConsole starts Python.
PYBIND11_EMBEDDED_MODULE(opensn_example, m)
{
  // pyopensn registers the OpenSn classes that opensn_example uses, such as the mesh.
  py::module_::import("pyopensn");
  example::WrapExample(m);
}

int
main(int argc, char** argv)
{
  // RunConsole starts and stops Python, MPI, the GPU, and PETSc, in the order that the console
  // requires, and runs the input given with -i.
  return opensnpy::RunConsole<opensnpy::PyApp>(argc, argv);
}
