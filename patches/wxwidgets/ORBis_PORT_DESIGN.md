# Orbis port design notes

## Why wxUniversal

The wxWidgets FAQ describes wxUniversal as a way to implement controls in wxWidgets itself, allowing a new port to focus on low-level classes such as device contexts, windows and top-level windows. It specifically suggests starting a new port by skeletonizing the closest existing port and implementing wxWindow, wxTopLevelWindow, wxFrame and wxDialog first.

Reference: https://wxwidgets.org/docs/faq/general/

## Orbis primitives

The OpenOrbis toolchain includes:

- VideoOut APIs for registering framebuffer buffers and submitting flips.
- Pad APIs including scePadInit, scePadOpen, scePadRead and scePadClose.
- A graphics sample that renders on the CPU into the framebuffer and presents it through VideoOut.

References:
- https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/tree/master/samples/graphics
- https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/blob/master/include/orbis/Pad.h

## Initial architecture

```
wxWidgets public API
        |
wxUniversal generic controls
        |
Orbis wx port (new)
  - wxApp / event loop
  - wxWindow / wxTopLevelWindow
  - wxFrame / wxDialog
  - wxDC / wxMemoryDC / wxPaintDC
  - timer and input translation
        |
Orbis platform adapter
  - VideoOut framebuffer
  - Pad polling
  - filesystem / sockets / clocks
        |
OpenOrbis toolchain and Orbis OS
```

## Implementation order

1. Establish the Orbis framebuffer lifecycle independently: initialize VideoOut, allocate and register buffers, draw a test pattern, submit flips, and clean up.
2. Establish Pad lifecycle and translate button edges into a small platform-neutral event structure.
3. Integrate the framebuffer as the backing store for wxDC and implement clipping, blitting and text rendering.
4. Implement the minimal window hierarchy and event dispatch required by a wxWidgets sample.
5. Add generic controls, dialogs, clipboard and timers as needed by FileZilla.
6. Build the wxWidgets sample PKG and test on hardware.

## Important constraints

- The framebuffer and input adapters are not themselves a wxWidgets port.
- Do not claim success based only on a host build or a successful compile.
- Avoid importing GTK, X11, Wayland, SDL or desktop window-system assumptions into the Orbis target.
- Keep all upstream wxWidgets changes in a reproducible patch series.
- Keep FileZilla changes separate from wxWidgets changes.
