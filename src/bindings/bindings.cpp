#include <nanobind/nanobind.h>
#include <xatlas.h>

#define STRINGIFY(x) #x
#define MACRO_STRINGIFY(x) STRINGIFY(x)

namespace nb = nanobind;

const char *smoke_test(){return xatlas::StringForEnum(xatlas::AddMeshError::Success);}

NB_MODULE(_core, m){
  m.doc() = "Unofficial Python bindings for xatlas: automatic UV unwrapping and atlas packing for triangle meshes.";
#ifdef VERSION_INFO
  m.attr("__version__") = MACRO_STRINGIFY(VERSION_INFO);
#else
  m.attr("__version__") = "dev";
#endif
  m.def("smoke_test", &smoke_test);
}
