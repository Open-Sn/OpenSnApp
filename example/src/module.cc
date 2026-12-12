// SPDX-FileCopyrightText: 2026 The OpenSn Authors <https://open-sn.github.io/opensn/>
// SPDX-License-Identifier: MIT

#include "example.h"

PYBIND11_MODULE(opensn_example, m)
{
  // pyopensn checks mpi4py, selects the GPU, initializes PETSc, and registers the OpenSn classes
  // that opensn_example uses, such as the mesh.
  py::module_::import("pyopensn");
  example::WrapExample(m);
}
