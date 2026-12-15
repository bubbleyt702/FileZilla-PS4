#include "videoout_renderer.h"

#include <cstdio>

namespace {
void DrawTestPattern(VideoOutRenderer& renderer) {
    renderer.Clear(0x8014202B);
    renderer.FillRect(120, 120, 1680, 120, 0x802E86AB);
    renderer.FillRect(120, 300, 1680, 120, 0x8058A65C);
    renderer.FillRect(120, 480, 1680, 120, 0x80E0A13A);
    renderer.FillRect(120, 660, 1680, 120, 0x80B85C5C);
    renderer.FillRect(120, 840, 1680, 120, 0x807777AA);
}
}

int main() {
    // Keep diagnostics visible in the PS4 log while testing startup.
    setvbuf(stdout, nullptr, _IONBF, 0);
    std::puts("[FileZilla] Starting VideoOut test");

    VideoOutRenderer renderer;
    if (!renderer.Initialize()) {
        std::puts("[FileZilla] VideoOut initialization failed");
        for (;;) {
        }
    }

    std::puts("[FileZilla] VideoOut initialized; entering frame loop");

    // Keep both registered buffers populated. Present() waits for the flip
    // before switching to the other buffer, so every submitted buffer is
    // redrawn before it is displayed.
    for (;;) {
        DrawTestPattern(renderer);
        if (!renderer.Present()) {
            std::puts("[FileZilla] VideoOut frame presentation failed");
            for (;;) {
            }
        }
    }
}
