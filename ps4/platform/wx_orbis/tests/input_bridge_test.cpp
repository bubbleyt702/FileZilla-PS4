#include "../input_bridge.h"

#include <cassert>

int main() {
    wxorbis::InputBridge bridge;
    wxorbis::InputEvent events[8];

    wxorbis::PadSnapshot state{};
    state.buttons = wxorbis::ButtonCross | wxorbis::ButtonRight;

    unsigned count = bridge.Poll(state, events, 8);
    assert(count == 2);

    // A held button must not emit another press event.
    count = bridge.Poll(state, events, 8);
    assert(count == 0);

    // Releasing and pressing again must emit a new event.
    state.buttons = wxorbis::ButtonNone;
    assert(bridge.Poll(state, events, 8) == 0);
    state.buttons = wxorbis::ButtonCross;
    assert(bridge.Poll(state, events, 8) == 1);
    assert(events[0].action == wxorbis::InputAction::Activate);

    bridge.Reset();
    assert(bridge.Poll(state, events, 8) == 1);
    return 0;
}
