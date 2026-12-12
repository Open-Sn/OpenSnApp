// SPDX-FileCopyrightText: 2025 The OpenSn Authors <https://open-sn.github.io/opensn/>
// SPDX-License-Identifier: MIT

#pragma once

#include "framework/parameters/parameter_block.h"
#include <pybind11/pybind11.h>
#include <vector>

namespace py = pybind11;
namespace opensn
{

/// Binds the ROM classes in `ROM`, the module opensn_rom.
void WrapROM(py::module& ROM);

/// Translate a Python dictionary into a ParameterBlock.
ParameterBlock kwargs_to_param_block(const py::kwargs& params);

} // namespace opensn