#pragma once

namespace bitscale {
namespace core {

// Minimal error signaling. Encoders currently return bool from encode();
// this enum is here so richer error reporting can be added later
// without changing the public encode() signatures.
enum class ErrorCode
{
    None = 0,
    CapacityExceeded,
    ValueOutOfRange,
    InvalidBitWidth
};

} // namespace core
} // namespace bitscale
