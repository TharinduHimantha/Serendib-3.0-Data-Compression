#pragma once
#include <cstdint>
#include <cmath>
#include "../../core/BitWriter.h"

namespace bitscale {
namespace encoding {
namespace techniques {

// Reusable encoding TECHNIQUE, not a sensor. Any sensor whose readings
// are floats and behave well under delta-encoding (temperature,
// pressure-as-float, etc.) can own one of these internally.
//
// Rules:
//  - delta = current - previous, scaled by 10000, rounded to an integer.
//  - Encoded into 15 bits: bit 14 (MSB) = sign, bits 13..0 = magnitude.
//  - Assumes |delta| <= 10000 (magnitude fits in 14 bits, max 16383).
//
// ASSUMPTION (not specified): the first call has no previous value, so
// it establishes the baseline (delta = 0 for that first call).
template <std::size_t MaxBytes>
class FloatDeltaEncoding
{
public:
    static constexpr uint8_t kBitWidth = 15;
    static constexpr uint8_t kMagnitudeBits = 14;
    static constexpr float kScale = 10000.0f;
    static constexpr int32_t kMaxMagnitude = 10000; // per spec assumption

    // Encodes `current` relative to the previous call, appends it to
    // `writer`, and updates internal state. Returns false (and leaves
    // both state and writer untouched) if out of range or out of space.
    bool encodeDelta(float current, core::BitWriter<MaxBytes>& writer)
    {
        float previousValue = initialized_ ? previous_ : current;
        float delta = current - previousValue;

        int32_t scaled = static_cast<int32_t>(std::lround(delta * kScale));

        bool sign = scaled < 0;
        int32_t magnitude = sign ? -scaled : scaled;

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
        previous_ = 0.0f;
        initialized_ = false;
    }

private:
    float previous_ = 0.0f;
    bool initialized_ = false;
};

} // namespace techniques
} // namespace encoding
} // namespace bitscale
