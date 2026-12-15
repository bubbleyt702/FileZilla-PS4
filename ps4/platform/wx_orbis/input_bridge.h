#pragma once

#include <cstdint>

namespace wxorbis {

// Platform-neutral button bits. The Orbis Pad adapter will translate
// OrbisPadData into this normalized representation.
enum Button : std::uint32_t {
    ButtonNone   = 0,
    ButtonUp     = 1u << 0,
    ButtonDown   = 1u << 1,
    ButtonLeft   = 1u << 2,
    ButtonRight  = 1u << 3,
    ButtonCross  = 1u << 4,
    ButtonCircle = 1u << 5,
    ButtonSquare = 1u << 6,
    ButtonTriangle = 1u << 7,
    ButtonL1     = 1u << 8,
    ButtonR1     = 1u << 9,
    ButtonL2     = 1u << 10,
    ButtonR2     = 1u << 11,
    ButtonOptions = 1u << 12,
    ButtonShare  = 1u << 13
};

struct PadSnapshot {
    std::uint32_t buttons = ButtonNone;
    std::int16_t leftX = 0;
    std::int16_t leftY = 0;
    std::int16_t rightX = 0;
    std::int16_t rightY = 0;
};

enum class InputAction : std::uint8_t {
    NavigateUp,
    NavigateDown,
    NavigateLeft,
    NavigateRight,
    Activate,
    Cancel,
    Context,
    Menu
};

struct InputEvent {
    InputAction action;
};

class InputBridge {
public:
    // Returns newly pressed navigation/action events. Holding a button does
    // not repeatedly emit events; repeat timing belongs to the wx event loop.
    unsigned Poll(const PadSnapshot& current, InputEvent* output,
                  unsigned outputCapacity);

    void Reset() noexcept;

private:
    std::uint32_t previousButtons_ = ButtonNone;
};

} // namespace wxorbis
