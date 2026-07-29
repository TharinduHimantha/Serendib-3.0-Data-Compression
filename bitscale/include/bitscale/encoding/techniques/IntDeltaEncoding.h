#pragma once
#include <cstdint>
#include <cstdlib>
#include "../../core/BitWriter.h"

namespace bitscale {
namespace encoding {
namespace techniques {

// Reusable encoding TECHNIQUE, not a sensor. Any sensor whose readings
// are integers and behave well under delta-encoding (pressure-as-int,
// a counter, etc.) can own one of these internally.
//
// Rules:
//  - delta = current - previous.
//  - Encoded into 6 bits: bit 5 (MSB) = sign, bits 4..0 = magnitude.
//  - Spec states "assume max difference will be +-32".
//
// FLAG (unchanged from before, still applies): 5 magnitude bits can
// only represent 0..31 unsigned, so a magnitude of exactly 32 is
// rejected rather than silently wrapped. Confirm whether the intended
// range is |delta| <= 31, or whether this field should be 7 bits
// instead.
//
// ASSUMPTION (not specified): first call establishes baseline
// (delta = 0).
template <std::size_t MaxBytes>
class IntDeltaEncoding
{
public:
    static constexpr uint8_t kBitWidth = 6;
    static constexpr uint8_t kMagnitudeBits = 5;
    static constexpr int32_t kMaxMagnitude = 31; // see FLAG above

    bool encodeDelta(int32_t current, core::BitWriter<MaxBytes>& writer)
    {
        int32_t previousValue = initialized_ ? previous_ : current;
        int32_t delta = current - previousValue;

        bool sign = delta < 0;
        int32_t magnitude = sign ? -delta : delta;

        if (magnitude > kMaxMagnitude) {
            return false;
        }

        uint32_t encoded = (static_cast<uint32_t>(sign) << kMagnitudeBits) |
                            (static_cast<uint32_t>(magnitude) &
                             ((1u << kMagnitudeBits) - 1u));

        if (!writer.writeBits(encoded, kBitWidth)) {
            return false;
        }

        previous_ = current;
        initialized_ = true;
        return true;
    }

    uint8_t bitWidth() const { return kBitWidth; }

    void reset()
    {
        previous_ = 0;
        initialized_ = false;
    }

private:
    int32_t previous_ = 0;
    bool initialized_ = false;
};

} // namespace techniques
} // namespace encoding
} // namespace bitscale
