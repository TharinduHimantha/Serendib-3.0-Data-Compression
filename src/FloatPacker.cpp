#include "FloatPacker.h"
#include <cmath>

PackStatus FloatPacker::packFloats(float f1, float f2, uint16_t& outPacked) {
    // 1. Process 10-bit Decimal Part of f2
    float intPart2;
    float fracPart2 = std::modf(f2, &intPart2);

    uint16_t decimal10Bit = static_cast<uint16_t>(std::round(std::abs(fracPart2) * 1000.0f));
    if (decimal10Bit > 999) {
        decimal10Bit = 999;
    }

    // 2. Process 5-bit Difference (f1_int - f2_int)
    int32_t int1 = static_cast<int32_t>(f1);
    int32_t int2 = static_cast<int32_t>(intPart2);
    int32_t diff = int1 - int2;

    if (std::abs(diff) > 15) {
        return PackStatus::DifferenceOutOfRange;
    }

    uint8_t diff5Bit = 0;
    if (diff < 0) {
        diff5Bit |= (1 << 4); // Sign Bit (1 = negative)
    }
    diff5Bit |= (static_cast<uint8_t>(std::abs(diff)) & 0x0F);

    // 3. Pack into 15 bits: [14..10: Diff] [9..0: Decimal]
    outPacked = (static_cast<uint16_t>(diff5Bit & 0x1F) << 10) | (decimal10Bit & 0x03FF);

    return PackStatus::Ok;
}

float FloatPacker::decodeF2(uint16_t packed, float f1) {
    // 1. Extract the 10-bit fractional part (Bits 0..9)
    uint16_t decimalPart = packed & 0x03FF;
    float frac2 = static_cast<float>(decimalPart) / 1000.0f;

    // 2. Extract the 5-bit difference (Bits 10..14)
    uint8_t diff5Bit = (packed >> 10) & 0x1F;
    bool isNegative = (diff5Bit & 0x10) != 0; // Check Sign Bit (Bit 4)
    int8_t magnitude = diff5Bit & 0x0F;       // Lower 4 bits

    int8_t diff = isNegative ? -magnitude : magnitude;

    // 3. Reconstruct int2: diff = int1 - int2  =>  int2 = int1 - diff
    int32_t int1 = static_cast<int32_t>(f1);
    int32_t int2 = int1 - diff;

    // 4. Combine reconstructed integer and fractional parts
    // Handle sign correctly for f2
    if (int2 < 0) {
        return static_cast<float>(int2) - frac2;
    }
    return static_cast<float>(int2) + frac2;
}