#include <cstdio>
#include "bitscale/frame/FrameBuilder.h"
#include "bitscale/sensors/TemperatureEncoder.h"
#include "bitscale/sensors/PressureEncoder.h"

int main()
{
    using namespace bitscale;

    // Max size (bytes) of a single frame -- tune to your payload budget.
    constexpr std::size_t kPayloadCapacityBytes = 32;

    frame::FrameBuilder<kPayloadCapacityBytes> frame;

    sensors::TemperatureEncoder<kPayloadCapacityBytes> temperature;
    sensors::PressureEncoder<kPayloadCapacityBytes> pressure;

    // First reading of each sensor: no previous value yet, so this
    // establishes the baseline (delta = 0). See ASSUMPTION comments
    // in encoding/techniques/FloatDeltaEncoding.h / IntDeltaEncoding.h.
    frame.add(temperature, 22.345f);
    frame.add(pressure, 1013);

    // Subsequent readings: encoded as deltas from the previous call.
    frame.add(temperature, 22.410f); // delta = +0.065 -> scaled +650
    frame.add(pressure, 1011);       // delta = -2

    frame::Payload<kPayloadCapacityBytes> payload = frame.finalize();

    std::printf("Payload (%zu byte(s)): ", payload.length);
    for (std::size_t i = 0; i < payload.length; ++i) {
        std::printf("%02X ", payload.bytes[i]);
    }
    std::printf("\n");

    return 0;
}
