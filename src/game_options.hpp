// The Game tab of the overlay menu: control options the original doesn't have.
#pragma once

#include "gcrt/devices.hpp"

namespace lm::options {

// During gcrt::GameInfo::overlay_ready.
void register_page();
// gcrt::GameInfo::pad.
void adjust(gcrt::PadState& pad);

} // namespace lm::options
