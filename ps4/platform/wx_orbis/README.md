# wxWidgets Orbis platform layer

This directory contains the first native display adapter for the planned wxWidgets Orbis port.

## Implemented

- `videoout_renderer.{h,cpp}`: CPU framebuffer allocation in Orbis direct memory, linear VideoOut buffer registration, rectangle fills, flip submission, and flip-event synchronization.
- `videoout_smoke.cpp`: standalone diagnostic-screen entry point.
- `input_bridge.{h,cpp}`: platform-neutral DualShock button-edge translation, covered by the host-side CI test.
- `Makefile`: builds the Orbis executable, creates package metadata, and produces an installable PKG using OpenOrbis and LibOrbisPkg.
- `.github/workflows/videoout-smoke-build.yml`: builds the PKG on GitHub Actions and publishes it as an asset on the GitHub Releases tab.

## Build outputs

A successful build produces:

- `build/output/eboot.bin`
- `build/output/videoout-smoke.elf`
- `build/output/videoout-smoke.oelf`
- `build/output/IV0000-FZPS40001_00-FZVIDEOOUTTEST01.pkg`

The workflow uploads the executable files and PKG as an Actions artifact. For pushes to `main` and manual workflow runs, it also creates a GitHub Release with a versioned PKG asset (`v0.1.RUN_NUMBER`). Pull-request builds do not publish releases.

## Verification status

The executable-only build passed in GitHub Actions. PKG creation and release publishing are newly added and must pass their own workflow run. Even after the package is published, install and test it on a PS4 before claiming that VideoOut display output works on hardware.

## Next steps

1. Confirm the packaging workflow creates and publishes the PKG.
2. Install the smoke-test PKG and test the diagnostic screen on PS4.
3. Connect the renderer to wxWidgets device-context and window classes.

See [the port design](../../../patches/wxwidgets/ORBis_PORT_DESIGN.md).
