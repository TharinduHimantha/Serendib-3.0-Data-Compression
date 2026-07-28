#include <iostream>
#include <iomanip>
#include "FloatPacker.h"

int main() {
    float originalF1 = 20.123f;
    float originalF2 = 12.456f;
    uint16_t packedPayload = 0;

    // --- ENCODE ---
    PackStatus status = FloatPacker::packFloats(originalF1, originalF2, packedPayload);

    if (status == PackStatus::Ok) {
        std::cout << "Original f1: " << originalF1 << "\n";
        std::cout << "Original f2: " << originalF2 << "\n";
        std::cout << "Packed 15-bit Payload: 0x" << std::hex << packedPayload << "\n\n";

        // --- DECODE (Assuming only packedPayload and f1 are received) ---
        float decodedF2 = FloatPacker::decodeF2(packedPayload, originalF1);

        std::cout << std::fixed << std::setprecision(3);
        std::cout << "Reconstructed f2: " << decodedF2 << "\n";
    }
    else {
        std::cout << "Encoding failed: Difference >= 16!\n";
    }

    return 0;
}