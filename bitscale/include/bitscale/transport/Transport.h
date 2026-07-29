#pragma once
#include <cstddef>
#include "../frame/Payload.h"

namespace bitscale {
namespace transport {

// PLACEHOLDER -- intentionally left mostly empty.
//
// No requirements were given yet for the transport-specific parts
// (CAN framing/IDs, UART framing, BLE characteristic writes, LoRa
// payload limits, retries, addressing, etc). Once a specific target
// transport is chosen, implement it as a concrete class here, e.g.:
//
//   class UartTransport : public Transport<MaxBytes> { ... };
//
// The frame builder and payload are already transport-agnostic, so
// nothing above this layer needs to change when a transport is added.
template <std::size_t MaxBytes>
class Transport
{
public:
    virtual ~Transport() = default;

    // virtual bool send(const frame::Payload<MaxBytes>& payload) = 0;
};

} // namespace transport
} // namespace bitscale
