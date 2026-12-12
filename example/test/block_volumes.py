#!/usr/bin/env python3
# -*- coding: utf-8 -*-

"""
Block volumes of a 2D mesh (2 ranks).

A 4 x 4 mesh of the unit square has block ID 1 in the central square
[0.25, 0.75] x [0.25, 0.75] and 0 elsewhere, so the blocks have the exact areas
0.25 and 0.75, and block 2, which has no cells, has area 0. Any partition of
the mesh between the 2 ranks splits both blocks, so BlockVolume must add the
sums of both ranks. The input runs unchanged with the console application,
which provides opensn_example as a built-in module, and with the Python module
opensn_example. An input must not share the module's name, or it would import
itself.
"""

from opensn_example import BlockVolume
from pyopensn.context import Log
from pyopensn.logvol import RPPLogicalVolume
from pyopensn.mesh import OrthogonalMeshGenerator

if __name__ == "__main__":
    nodes = [0.25 * i for i in range(5)]
    grid = OrthogonalMeshGenerator(node_sets=[nodes, nodes]).Execute()
    grid.SetUniformBlockID(0)
    center = RPPLogicalVolume(
        xmin=0.25, xmax=0.75, ymin=0.25, ymax=0.75, infz=True
    )
    grid.SetBlockIDFromLogicalVolume(center, 1, True)

    block_volume = BlockVolume(mesh=grid)
    for block_id in (0, 1, 2):
        volume = block_volume.Compute(block_id=block_id)
        Log(f"BLOCK_VOLUME_{block_id}={volume:.15e}")
