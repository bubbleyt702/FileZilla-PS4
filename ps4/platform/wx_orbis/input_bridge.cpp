#include "input_bridge.h"

namespace wxorbis {
namespace {

struct Mapping {
    std::uint32_t mask;
    InputAction action;
};

constexpr Mapping kMappings[] = {
    {ButtonUp, InputAction::NavigateUp},
    {ButtonDown, InputAction::NavigateDown},
    {ButtonLeft, InputAction::NavigateLeft},
    {ButtonRight, InputAction::NavigateRight},
    {ButtonCross, InputAction::Activate},
    {ButtonCircle, InputAction::Cancel},
    {ButtonSquare, InputAction::Context},
    {ButtonOptions, InputAction::Menu},
};

} // namespace

unsigned InputBridge::Poll(const PadSnapshot& current, InputEvent* output,
                           unsigned outputCapacity) {
    const std::uint32_t pressed = current.buttons & ~previousButtons_;
    previousButtons_ = current.buttons;

    unsigned written = 0;
    for (const Mapping& mapping : kMappings) {
        if ((pressed & mapping.mask) == 0)
            continue;

        if (output && written < outputCapacity)
            output[written] = InputEvent{mapping.action};
        ++written;
    }

    return written;
}

void InputBridge::Reset() noexcept {
    previousButtons_ = ButtonNone;
}

} // namespace wxorbis
