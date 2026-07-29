#pragma once
#include <cstdint>
#include <cstddef>
#include "../core/BitWriter.h"

namespace bitscale {
namespace encoding {

// Abstract interface every sensor encoder implements.
//
// ValueType - the raw sensor reading type (float, int32_t, a struct, ...)
// MaxBytes  - capacity of the shared BitWriter this encoder writes into;
//             must match the FrameBuilder/BitWriter it will be used with.
//
// Encoders own all sensor-specific intelligence: previous-value state,
// delta computation, bit-width decisions, scaling, escape codes, etc.
// The framework only ever calls encode() and never touches history.
template <typename ValueType, std::size_t MaxBytes>
class SensorEncoder
{
public:
    virtual ~SensorEncoder() = default;

    // Encodes `current`, appends the result to `writer`, and updates
    // this encoder's internal state for the next call.
    // Returns false on failure (e.g. value out of the assumed range,
    // or the writer ran out of capacity) and leaves internal state and
    // the writer unchanged in that case.
    virtual bool encode(ValueType current, core::BitWriter<MaxBytes>& writer) = 0;

    // Number of bits this encoder appends per successful encode() call.
    virtual uint8_t bitWidth() const = 0;
};

} // namespace encoding
} // namespace bitscale
