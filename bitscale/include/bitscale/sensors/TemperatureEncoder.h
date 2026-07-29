#pragma once
#include <cstdint>
#include "../encoding/SensorEncoder.h"
#include "../encoding/techniques/FloatDeltaEncoding.h"

namespace bitscale {
namespace sensors {

// Owns temperature-specific meaning. The actual bit-compression logic
// (delta, scaling, sign/magnitude packing) is delegated to the shared
// FloatDeltaEncoding technique -- this class just says "temperature
// readings use float-delta encoding". If temperature ever needs
// sensor-specific behavior on top (e.g. an escape code for a sensor
// fault, clamping to a valid physical range), that logic goes here,
// around the shared technique, without touching the technique itself.
template <std::size_t MaxBytes>
class TemperatureEncoder : public encoding::SensorEncoder<float, MaxBytes>
{
public:
    bool encode(float current, core::BitWriter<MaxBytes>& writer) override
    {
        return technique_.encodeDelta(current, writer);
    }

    uint8_t bitWidth() const override { return technique_.bitWidth(); }

    void reset() { technique_.reset(); }

private:
    encoding::techniques::FloatDeltaEncoding<MaxBytes> technique_;
};

} // namespace sensors
} // namespace bitscale
