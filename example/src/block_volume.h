// SPDX-FileCopyrightText: 2026 The OpenSn Authors <https://open-sn.github.io/opensn/>
// SPDX-License-Identifier: MIT

#pragma once

#include <memory>

namespace opensn
{
class Mesh;
}

namespace example
{

/// Measures the volume of the cells of a mesh that have a given block ID.
class BlockVolume
{
public:
  /// Measures the cells of `mesh`.
  explicit BlockVolume(std::shared_ptr<const opensn::Mesh> mesh);

  /**
   * Returns the total volume of the cells with block ID `block_id`, summed over all ranks.
   * Collective: every rank calls it. A 2D mesh gives the area.
   */
  double Compute(unsigned int block_id) const;

private:
  std::shared_ptr<const opensn::Mesh> mesh_;
};

} // namespace example
