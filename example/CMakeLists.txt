cmake_minimum_required(VERSION 3.29)
project(OpenSnExample LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Finds OpenSn and the dependencies it was built with, including MPI, PETSc, Python, and pybind11.
find_package(OpenSn CONFIG REQUIRED)
message(STATUS "Found OpenSn ${OpenSn_VERSION} (from: ${OpenSn_DIR})")

set(EXAMPLE_SRCS src/example.cc src/block_volume.cc)

# The Python module, which inputs import along with pyopensn. It links only opensn::opensn, so it
# and pyopensn share one copy of OpenSn.
pybind11_add_module(opensn_example src/module.cc ${EXAMPLE_SRCS})
target_link_libraries(opensn_example PRIVATE opensn::opensn)

# The console application, which runs inputs like opensn and provides opensn_example as a built-in
# module.
add_executable(example_app_exec src/main.cc ${EXAMPLE_SRCS})
target_link_libraries(example_app_exec PRIVATE opensn::opensn opensn::libopensnpy)
