# wxWidgets Orbis platform layer

This directory is reserved for the native Orbis implementation used by the wxWidgets port.

The backend is being developed in layers:

1. VideoOut framebuffer and presentation.
2. DualShock 4 input polling and event translation.
3. wxWidgets window, drawing and event-loop integration.

The implementation is intentionally not represented as complete yet. The next code milestone is a standalone Orbis framebuffer test using the documented OpenOrbis graphics sample as the reference, followed by a wxWidgets wxUniversal sample.

See [the port design](../../../patches/wxwidgets/ORBis_PORT_DESIGN.md).
