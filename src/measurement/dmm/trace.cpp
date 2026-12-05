#include "openosc/measurement/dmm/trace.hpp"
#include <type_traits>
namespace openosc::dmm {
static_assert(std::is_trivial<Trace>::value, "Recorder must require no dynamic initialization");
static_assert(sizeof(Trace)==4612, "Unexpected recorder size");
namespace {
alignas(8) Trace recorder __attribute__((section(".dmm_trace"),used));
}
Trace &Trace::instance() { return recorder; }
}
