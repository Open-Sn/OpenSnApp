// SPDX-FileCopyrightText: 2025 The OpenSn Authors <https://open-sn.github.io/opensn/>
// SPDX-License-Identifier: MIT

#include "rom_py_app.h"
#include "python/lib/run_console.h"

int
main(int argc, char** argv)
{
  return opensnpy::RunConsole<rompy::ROMApp>(argc, argv);
}
