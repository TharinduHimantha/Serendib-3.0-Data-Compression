#pragma once
#include <cstddef>
#include "../core/BitWriter.h"
#include "../core/Config.h"
#include "../encoding/SensorEncoder.h"
#include "Payload.h"

namespace bitscale {
namespace frame {

// Owns the shared bit stream and drives sensor encoders into it.
// This is the main type applications interact with. The application
// never performs delta math, bit packing, or padding itself -- it
// only calls add() per sensor reading and finalize() once per frame.
//
// MaxBytes bounds the size of a single frame (no dynamic allocation).
template <std::size_t MaxBytes>
class FrameBuilder
{
public:
    explicit FrameBuilder(core::Config config = core::Config{})
        : config_(config)
    {
    }

    // frame.add(temperatureEncoder, temperature);
    template <typename ValueType>
    bool add(encoding::SensorEncoder<ValueType, MaxBytes>& encoder, ValueType value)
    {
        return encoder.encode(value, writer_);
    }

    // Applies the configured padding policy (if the stream isn't
    // already byte-aligned) and returns the transmission-ready payload.
    // Does NOT reset the internal stream -- call reset() to start a
    // new frame.
    Payload<MaxBytes> finalize()
    {
        std::size_t bitCount = writer_.bitCount();
        std::size_t remainder = bitCount % 8;

        if (remainder != 0) {
            uint8_t padBits = static_cast<uint8_t>(8 - remainder);
            uint32_t padValue = (config_.padding == core::PaddingPolicy::OnePadding)
                                     ? ((1u << padBits) - 1u)
                                     : 0u;
            writer_.writeBits(padValue, padBits);
        }

        Payload<MaxBytes> payload;
        payload.bytes = writer_.data();
        payload.length = writer_.byteCount();
        return payload;
    }

    // Clears the bit stream back to "nothing", ready for the next frame.
    void reset() { writer_.reset(); }

    const core::BitWriter<MaxBytes>& writer() const { return writer_; }

private:
    core::BitWriter<MaxBytes> writer_;
    core::Config config_;
};

} // namespace frame
} // namespace bitscale
