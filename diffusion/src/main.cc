// SPDX-FileCopyrightText: 2025 The OpenSn Authors <https://open-sn.github.io/opensn/>
// SPDX-License-Identifier: MIT

#include "diff_py_app.h"
#include "opensn/python/lib/run_console.h"

int
main(int argc, char** argv)
{
  return opensnpy::RunConsole<diffpy::DiffApp>(argc, argv);
}
