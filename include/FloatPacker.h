#pragma once

#include <cstdint>

enum class PackStatus {
    Ok,
    DifferenceOutOfRange
};

class FloatPacker {
public:
    /**
     * @brief Packs f1 and f2 into a 15-bit encoded integer.
     */
    static PackStatus packFloats(float f1, float f2, uint16_t& outPacked);

    /**
     * @brief Decodes and reconstructs f2 given f1 and the 15-bit packed integer.
     *
     * @param packed The 15-bit encoded data payload
     * @param f1 The known first float value
     * @return float The reconstructed second float (f2)
     */
    static float decodeF2(uint16_t packed, float f1);
};