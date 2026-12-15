# wxWidgets Orbis backend

This directory contains the PS4-specific wxWidgets port work. It is an **in-progress port**, not a working wxWidgets build.

## Chosen approach

Use wxUniversal controls for the first port. The wxWidgets FAQ explicitly recommends wxUniversal for new platforms because it supplies generic controls and reduces the platform-specific work to the low-level windowing, drawing and device-context layer.

The Orbis port must provide at least:

- platform selection and setup headers;
- application initialization and event-loop integration;
- top-level windows and child-window lifetime/geometry;
- a software drawing surface and device contexts;
- text measurement and font handling;
- timers, clipboard and filesystem integration as feasible;
- DualShock 4 navigation and text-entry integration.

## Hardware API boundary

The first renderer will use the OpenOrbis VideoOut framebuffer path. The OpenOrbis graphics sample documents CPU rendering into a framebuffer and presentation through libSceVideoOut. Controller input will use the OpenOrbis Pad API. Do not introduce SDL or a replacement application UI.

## Source pin

Initial target: wxWidgets **v3.2.11**. This is a stable 3.2 release and is compatible with the FileZilla 3.2-era API requirement only after confirming the selected FileZilla revision. Before integrating upstream source, record the exact wxWidgets commit SHA and archive checksum in the build manifest.

## Current implementation status

- [x] Port architecture selected (wxUniversal + Orbis low-level backend).
- [x] Orbis display/input API research recorded.
- [ ] wxWidgets platform headers and port-selection integration.
- [ ] Native VideoOut surface implementation.
- [ ] wxWindow/wxTopLevelWindow/wxFrame/wxDialog implementation.
- [ ] Device-context drawing and text rendering.
- [ ] Event loop and DS4 event translation.
- [ ] OpenOrbis cross-build.
- [ ] PKG launch and hardware validation.

Nothing in this folder should be described as a completed backend until the sample builds, packages, launches and renders on a real PS4.
