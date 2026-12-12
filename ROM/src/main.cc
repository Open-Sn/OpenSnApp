// SPDX-FileCopyrightText: 2025 The OpenSn Authors <https://open-sn.github.io/opensn/>
// SPDX-License-Identifier: MIT

#include "py_wrappers.h"
#include "python/lib/py_app.h"
#include "python/lib/run_console.h"
#include <pybind11/embed.h>

// The console provides opensn_rom as a built-in module, as it provides pyopensn.
PYBIND11_EMBEDDED_MODULE(opensn_rom, m)
{
  // pyopensn registers the OpenSn classes that the ROM classes use.
  py::module_::import("pyopensn");
  opensn::WrapROM(m);
}

int
main(int argc, char** argv)
{
  return opensnpy::RunConsole<opensnpy::PyApp>(argc, argv);
}
