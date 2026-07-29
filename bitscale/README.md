# BitScale

Header-only C++17 telemetry bit-packing library for embedded systems,
structured per the BitScale architecture (core / encoding / sensors /
frame / transport / utilities).

## Layout

```
bitscale/
  include/bitscale/
    core/
      BitWriter.h     - fixed-capacity, allocation-free bit writer
      Config.h        - PaddingPolicy, Config
      Error.h         - ErrorCode (reserved for future richer errors)
    encoding/
      SensorEncoder.h - abstract interface every sensor encoder implements
      techniques/
        FloatDeltaEncoding.h - reusable float-delta TECHNIQUE (spec #1)
        IntDeltaEncoding.h   - reusable int-delta TECHNIQUE (spec #2)
    sensors/
      TemperatureEncoder.h - a sensor; uses FloatDeltaEncoding internally
      PressureEncoder.h    - a sensor; uses IntDeltaEncoding internally
    frame/
      Payload.h        - fixed-capacity output buffer
      FrameBuilder.h    - public API: add() sensors, finalize() a payload
    transport/
      Transport.h       - placeholder, empty (see note below)
    utilities/
      Utilities.h        - placeholder, empty (see note below)
  examples/
    main.cpp             - minimal usage example
```

## Techniques vs. sensors (this is the key structural change)

Float-delta and int-delta are **encoding techniques** -- generic,
sensor-agnostic bit-compression building blocks. They now live under
`encoding/techniques/` and know nothing about what kind of physical
quantity they're compressing.

**Sensors** (`sensors/TemperatureEncoder.h`, `sensors/PressureEncoder.h`)
are the domain-specific concept the application actually talks to.
A sensor encoder:
- owns a private instance of whichever technique fits its statistics
  (`TemperatureEncoder` holds a `FloatDeltaEncoding`; `PressureEncoder`
  holds an `IntDeltaEncoding`),
- implements the public `SensorEncoder<T, MaxBytes>` interface that
  `FrameBuilder` talks to,
- delegates the actual bit packing to its technique.

This means: multiple sensors can share the same technique (any
float-valued sensor that behaves like a slowly-changing quantity can
reuse `FloatDeltaEncoding`, e.g. temperature, humidity-as-float,
altitude), and a technique can be swapped out for a given sensor later
(e.g. if temperature outgrows plain delta encoding and needs an
adaptive scheme) without changing `FrameBuilder`, `BitWriter`, or any
other sensor.

Concretely, what changed from the previous version:
- `sensors/DeltaFloatEncoder.h` and `sensors/DeltaIntEncoder.h` were
  **removed**.
- Their logic moved, almost unchanged, into
  `encoding/techniques/FloatDeltaEncoding.h` and
  `encoding/techniques/IntDeltaEncoding.h`. The public method was
  renamed `encode()` -> `encodeDelta()` there, to make clear it's an
  internal building block, not the `SensorEncoder` interface method.
- Two real sensor classes were added: `TemperatureEncoder` (float) and
  `PressureEncoder` (int, as an illustrative second example -- swap
  for whatever your actual integer sensor is). Each is a thin wrapper:
  it implements `SensorEncoder`, holds one technique instance, and
  forwards to it.
- The application-facing API is unchanged in shape --
  `frame.add(temperature, value)` -- just now `temperature` is a
  `TemperatureEncoder`, not a raw `DeltaFloatEncoder`.

Adding a third sensor that also wants float-delta (say, a humidity
sensor reporting a float percentage) is now just:

```cpp
class HumidityEncoder : public encoding::SensorEncoder<float, MaxBytes> {
public:
    bool encode(float current, core::BitWriter<MaxBytes>& writer) override {
        return technique_.encodeDelta(current, writer);
    }
    uint8_t bitWidth() const override { return technique_.bitWidth(); }
private:
    encoding::techniques::FloatDeltaEncoding<MaxBytes> technique_;
};
```
-- no changes needed to `FloatDeltaEncoding`, `FrameBuilder`, or
`BitWriter`.

## Left empty on purpose

- **`transport/Transport.h`**: no target transport (CAN/UART/BLE/LoRa)
  or framing requirements were specified yet -- interface stub only.
- **`utilities/Utilities.h`**: nothing needs shared helpers yet (no
  CRC/checksum requested); left empty per the architecture rule that
  utilities are stateless and added as needed.

## Assumptions flagged in code (please confirm)

1. **First sample per sensor**: neither functionality spec says what
   happens before a "previous value" exists. Implemented as "first
   call establishes the baseline, encodes delta = 0" (see comments in
   `FloatDeltaEncoding.h` / `IntDeltaEncoding.h`).
2. **Int delta max ±32 vs 5 magnitude bits**: 5 magnitude bits only
   cover 0..31 unsigned, so a delta of exactly ±32 (spec's stated max)
   is rejected by `encodeDelta()` rather than silently wrapped. Confirm
   whether the intended range is |delta| <= 31, or whether the field
   should be 7 bits (1 sign + 6 magnitude) instead.

## Verified

`examples/main.cpp` was recompiled and rerun after this restructuring
(g++, `-std=c++17 -Wall -Wextra`); output bytes are identical to
before the restructuring (`00 00 00 28 A8 80`), confirming the change
is purely organizational and the bit-level behavior is unchanged.

## Building in Visual Studio

Since it's header-only, the simplest setup:

1. **File > New > Project > Empty Project** (C++).
2. Copy the `include/bitscale/` folder and `examples/main.cpp` into
   the project folder.
3. Right-click the project **> Properties > C/C++ > General >
   Additional Include Directories**, add the path to the `include`
   folder (the one containing the `bitscale` subfolder).
4. Right-click the project **> Properties > C/C++ > Language >
   C++ Language Standard**, set to **ISO C++17** (or later).
5. Right-click **Source Files > Add > Existing Item**, add
   `examples/main.cpp`.
6. Build and run (Ctrl+F5).

## Minimal usage

```cpp
#include "bitscale/frame/FrameBuilder.h"
#include "bitscale/sensors/TemperatureEncoder.h"
#include "bitscale/sensors/PressureEncoder.h"

using namespace bitscale;

constexpr std::size_t kCapacity = 32; // bytes

frame::FrameBuilder<kCapacity> frame;
sensors::TemperatureEncoder<kCapacity> temperature;
sensors::PressureEncoder<kCapacity> pressure;

frame.add(temperature, 22.345f);
frame.add(pressure, 1013);

frame::Payload<kCapacity> payload = frame.finalize();
// payload.bytes[0 .. payload.length-1] is ready to transmit
```
