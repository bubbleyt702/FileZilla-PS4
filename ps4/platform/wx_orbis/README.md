# wxWidgets Orbis platform layer

This directory contains the first native display adapter for the planned wxWidgets Orbis port.

## Implemented

- `videoout_renderer.{h,cpp}`: CPU framebuffer allocation in Orbis direct memory, linear VideoOut buffer registration, rectangle fills, flip submission, and flip-event synchronization.
- `videoout_smoke.cpp`: standalone diagnostic-screen entry point.
- `input_bridge.{h,cpp}`: platform-neutral DualShock button-edge translation, covered by the host-side CI test.
- `Makefile`: OpenOrbis build for the standalone VideoOut smoke executable.
- `.github/workflows/videoout-smoke-build.yml`: downloads OpenOrbis v0.5.4 and builds the Orbis executable on GitHub Actions.

## Build output

A successful native build produces:

- `build/output/eboot.bin`
- `build/output/videoout-smoke.elf`
- `build/output/videoout-smoke.oelf`

The workflow uploads these as a GitHub Actions artifact. This stage does not yet create an installable PKG.

## Verification status

The renderer and build configuration are committed, but the native build still needs to pass in GitHub Actions. Even after a successful build, the smoke test must be packaged and tested on a PS4 before we can claim that VideoOut display output works on hardware.

## Next steps

1. Confirm the OpenOrbis workflow compiles the renderer and creates the Orbis executable.
2. Add package metadata and build an installable smoke-test PKG.
3. Test the diagnostic screen on PS4.
4. Connect the renderer to wxWidgets device-context and window classes.

See [the port design](../../../patches/wxwidgets/ORBis_PORT_DESIGN.md).
