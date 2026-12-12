// SPDX-FileCopyrightText: 2026 The OpenSn Authors <https://open-sn.github.io/opensn/>
// SPDX-License-Identifier: MIT

#include "example.h"
#include "block_volume.h"
#include "framework/mesh/mesh/mesh.h"
#include <memory>

namespace example
{

void
WrapExample(py::module& m)
{
  // clang-format off
  auto block_volume = py::class_<BlockVolume, std::shared_ptr<BlockVolume>>(
    m,
    "BlockVolume",
    R"(
    Measures the volume of the cells of a mesh that have a given block ID.

    Wrapper of :cpp:class:`example::BlockVolume`.
    )"
  );
  block_volume.def(
    py::init(
      [](const std::shared_ptr<opensn::Mesh>& mesh)
      {
        return std::make_shared<BlockVolume>(mesh);
      }
    ),
    R"(
    Create a block volume for a mesh.

    Parameters
    ----------
    mesh: pyopensn.mesh.Mesh
        A mesh, for example from a mesh generator of ``pyopensn.mesh``.
    )",
    py::arg("mesh")
  );
  block_volume.def(
    "Compute",
    &BlockVolume::Compute,
    R"(
    Return the total volume of the cells with a block ID, summed over all ranks.

    Collective: every rank calls it. A 2D mesh gives the area.

    Parameters
    ----------
    block_id: int
        The block ID of the cells to measure.
    )",
    py::arg("block_id")
  );
  // clang-format on
}

} // namespace example
