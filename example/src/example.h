// SPDX-FileCopyrightText: 2026 The OpenSn Authors <https://open-sn.github.io/opensn/>
// SPDX-License-Identifier: MIT

#pragma once

#include <pybind11/pybind11.h>

namespace py = pybind11;

namespace example
{

/**
 * Binds the application's classes in `m`, the module opensn_example, which the Python module and
 * the console application both provide.
 */
void WrapExample(py::module& m);

} // namespace example
