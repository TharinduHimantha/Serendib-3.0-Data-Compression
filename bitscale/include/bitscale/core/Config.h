#pragma once

namespace bitscale {
namespace core {

// Policy applied by FrameBuilder when the bit stream is not a multiple
// of 8 bits at finalize() time.
enum class PaddingPolicy
{
    ZeroPadding,   // pad with 0 bits (default)
    OnePadding     // pad with 1 bits
    // ReservedPattern / CRCBits / Custom -- left out until a concrete
    // requirement for them exists.
};

struct Config
{
    PaddingPolicy padding = PaddingPolicy::ZeroPadding;
};

} // namespace core
} // namespace bitscale
