#pragma once
#include <cstdint>
#include <cstddef>
#include <array>

namespace bitscale {
namespace core {

// Fixed-capacity, allocation-free bit writer.
// MaxBytes defines the maximum size (in bytes) of the payload this
// writer can ever produce. No heap allocation is used, so MaxBytes
// must be chosen at compile time to fit the largest frame you intend
// to build.
template <std::size_t MaxBytes>
class BitWriter
{
public:
    BitWriter() : buffer_{}, bitPosition_(0) {}

    // Writes the lowest `numBits` bits of `value` into the stream,
    // most-significant-bit first. Returns false (and writes nothing)
    // if numBits is invalid or the write would exceed capacity.
    bool writeBits(uint32_t value, uint8_t numBits)
    {
        if (numBits == 0 || numBits > 32) {
            return false;
        }

        if (bitPosition_ + numBits > MaxBytes * 8) {
            return false; // capacity exceeded
        }

        for (int8_t i = static_cast<int8_t>(numBits) - 1; i >= 0; --i) {
            bool bit = (value >> i) & 0x1u;
            writeBit(bit);
        }

        return true;
    }

    // Clears the stream back to empty ("nothing"), ready for a new frame.
    void reset()
    {
        buffer_.fill(0);
        bitPosition_ = 0;
    }

    std::size_t bitCount() const { return bitPosition_; }
    std::size_t byteCount() const { return (bitPosition_ + 7) / 8; }
    std::size_t capacityBits() const { return MaxBytes * 8; }

    const std::array<uint8_t, MaxBytes>& data() const { return buffer_; }

private:
    void writeBit(bool bit)
    {
        std::size_t byteIndex = bitPosition_ / 8;
        uint8_t bitIndexFromMsb = static_cast<uint8_t>(7 - (bitPosition_ % 8));

        if (bit) {
            buffer_[byteIndex] |= static_cast<uint8_t>(1u << bitIndexFromMsb);
        }
        ++bitPosition_;
    }

    std::array<uint8_t, MaxBytes> buffer_;
    std::size_t bitPosition_;
};

} // namespace core
} // namespace bitscale
