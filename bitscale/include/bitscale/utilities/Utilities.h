#pragma once

namespace bitscale {
namespace utilities {

// PLACEHOLDER -- intentionally empty.
//
// Reserved for reusable, state-free helpers shared across sensor
// encoders (CRC, checksums, scaling, unit conversions, statistics,
// lookup tables). Nothing here yet because none of the current
// encoders (DeltaFloatEncoder, DeltaIntEncoder) need shared logic --
// add functions here as new sensors require them, per the
// architecture rule that utilities hold no application state.

} // namespace utilities
} // namespace bitscale
