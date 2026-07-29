#pragma once
#include <cstdint>
#include "../encoding/SensorEncoder.h"
#include "../encoding/techniques/IntDeltaEncoding.h"

namespace bitscale {
namespace sensors {

// Owns pressure-specific meaning (readings as whole-number hPa, say).
// Delegates the actual bit compression to the shared IntDeltaEncoding
// technique, same pattern as TemperatureEncoder. This is here as a
// second, illustrative example of an integer-valued sensor reusing
// int-delta -- swap in whatever integer sensor you actually have
// (e.g. a raw ADC count, a counter) by copying this file's shape.
template <std::size_t MaxBytes>
class PressureEncoder : public encoding::SensorEncoder<int32_t, MaxBytes>
{
public:
    bool encode(int32_t current, core::BitWriter<MaxBytes>& writer) override
    {
        return technique_.encodeDelta(current, writer);
    }

    uint8_t bitWidth() const override { return technique_.bitWidth(); }

    void reset() { technique_.reset(); }

private:
    encoding::techniques::IntDeltaEncoding<MaxBytes> technique_;
};

} // namespace sensors
} // namespace bitscale
