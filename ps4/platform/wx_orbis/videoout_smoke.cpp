#include "videoout_renderer.h"

#include <cstdio>

int main() {
    VideoOutRenderer renderer;
    if (!renderer.Initialize()) {
        std::puts("VideoOut renderer initialization failed");
        for (;;) {
        }
    }

    // Static diagnostic screen: contrasting bands make buffer/pixel output
    // failures easier to distinguish from a blank display.
    renderer.Clear(0x8014202B);
    renderer.FillRect(120, 120, 1680, 120, 0x802E86AB);
    renderer.FillRect(120, 300, 1680, 120, 0x8058A65C);
    renderer.FillRect(120, 480, 1680, 120, 0x80E0A13A);
    renderer.FillRect(120, 660, 1680, 120, 0x80B85C5C);
    renderer.FillRect(120, 840, 1680, 120, 0x807777AA);

    if (!renderer.Present()) {
        std::puts("VideoOut frame presentation failed");
        for (;;) {
        }
    }

    // Homebrew titles should be exited through the PS button menu.
    for (;;) {
    }
}
