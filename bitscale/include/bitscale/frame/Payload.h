#pragma once
#include <cstdint>
#include <cstddef>
#include <array>

namespace bitscale {
namespace frame {

// Byte-aligned, transmission-ready result of FrameBuilder::finalize().
// Fixed-capacity (no heap allocation); `length` tells you how many of
// the leading bytes in `bytes` are actually valid.
template <std::size_t MaxBytes>
struct Payload
{
    std::array<uint8_t, MaxBytes> bytes{};
    std::size_t length = 0;
};

} // namespace frame
} // namespace bitscale
