# src/

**Location:** [repo root](../README.md) / `src/`

C++ sources for the application. This folder contains the main entry point, ROM implementation, and the Python-app bridge used to integrate with OpenSn problems.

## Key files

- [`main.cc`](main.cc)  
  Application entry point. It provides the ROM classes as the built-in module
  `opensn_rom`, so inputs import them with `from opensn_rom import ...`, and it
  runs the console through `RunConsole`.

- [`rom.cc`](rom.cc)  
  Top-level ROM plumbing/glue code, and `WrapROM`, which binds the ROM classes.

- [`py_wrappers.h`](py_wrappers.h)  
  C++ declarations for Python-facing wrappers (bindings/glue utilities).

- [`rom/`](rom/README.md)  
  ROM core implementation (problem definition, solver, structs).