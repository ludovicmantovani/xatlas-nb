#include <nanobind/nanobind.h>

namespace nb = nanobind;

NB_MODULE(_core, m){
  m.doc() = "Unofficial Python bindings for xatlas: automatic UV unwrapping and atlas packing for triangle meshes.";
}