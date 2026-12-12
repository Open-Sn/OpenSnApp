// SPDX-FileCopyrightText: 2026 The OpenSn Authors <https://open-sn.github.io/opensn/>
// SPDX-License-Identifier: MIT

#include "block_volume.h"
#include "framework/mesh/mesh/mesh.h"
#include "framework/runtime.h"
#include <utility>

namespace example
{

BlockVolume::BlockVolume(std::shared_ptr<const opensn::Mesh> mesh) : mesh_(std::move(mesh))
{
}

double
BlockVolume::Compute(unsigned int block_id) const
{
  // Each rank holds its own cells, so it sums their volumes, and the ranks add their sums.
  double local_volume = 0.0;
  for (const auto& cell : mesh_->GetLocalCells())
    if (cell->block_id == block_id)
      local_volume += cell->volume;

  double volume = 0.0;
  opensn::mpi_comm.all_reduce(local_volume, volume, mpi::op::sum<double>());
  return volume;
}

} // namespace example
