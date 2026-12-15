# Native PS4 Porting Plan

## Objective

Run the upstream FileZilla desktop application directly on Orbis OS while retaining its wxWidgets GUI. The PS4 acts as an FTP/SFTP client connecting to servers on PCs, phones, NAS devices, and other hosts.

## Target architecture

```
Upstream FileZilla application
        |
        +-- libfilezilla
        +-- protocol/security dependencies selected by upstream build options
        |
wxWidgets GUI and platform abstraction
        |
PS4-specific wxWidgets/Orbis backend and input integration
        |
OpenOrbis toolchain + Orbis SDK/sysroot
        |
Native executable and PS4 package
```

This is the target architecture, not a claim that these components already build on PS4.

## Gate 0 — upstream and licensing audit

- Identify the canonical FileZilla source distribution and supported release/tag.
- Record the exact source revision before compiling.
- Record FileZilla's license and the licenses of every enabled dependency.
- Derive the actual dependency graph from the selected upstream build files; do not assume optional dependencies are mandatory.
- Record the PS4 toolchain version and supported C++ standard/library ABI.

**Exit condition:** reproducible source manifest and dependency/license inventory.

## Gate 1 — wxWidgets feasibility (first technical proof)

- Select a wxWidgets release compatible with the chosen FileZilla revision.
- Inspect wxWidgets platform ports and identify the minimum native windowing, event, drawing, font, clipboard, filesystem, timer, and input APIs required.
- Determine whether an existing backend can be adapted or an Orbis backend is required.
- Build the smallest wxWidgets GUI sample with the PS4 toolchain.
- Launch it as a native PS4 homebrew application.
- Verify rendering, event dispatch, text input, controller navigation, and clean shutdown.

**Exit condition:** a real PS4 package launches a wxWidgets sample on hardware. A Linux-hosted compile alone does not pass this gate.

## Gate 2 — supporting libraries

Build only dependencies confirmed necessary by the selected FileZilla configuration. Candidate areas include libfilezilla, TLS/crypto, compression, SQLite, and SSH/SFTP support. Their exact versions and necessity must come from the pinned upstream build configuration.

**Exit condition:** dependency artifacts link in a minimal native test executable.

## Gate 3 — original FileZilla application

- Cross-compile upstream FileZilla with the PS4 wxWidgets build.
- Keep upstream UI and transfer logic intact.
- Add only platform-specific fixes and controller mappings.
- Resolve unsupported APIs one at a time and document every patch.

**Exit condition:** original FileZilla UI starts on PS4 and performs a basic FTP login and directory listing.

## Gate 4 — native functionality

Test in order:
1. Site Manager persistence.
2. FTP passive mode and directory listing.
3. Upload and download.
4. Transfer queue and progress.
5. Rename, create directory, and delete.
6. Interrupted transfer behavior.
7. SFTP/FTPS only if dependencies and platform APIs are viable.
8. DualShock 4 navigation and text entry.

## Gate 5 — packaging and release

- Generate the native executable using the verified PS4 toolchain.
- Create package metadata and assets.
- Build a PKG in CI.
- Publish artifacts and release notes.
- Mark hardware compatibility only after testing on the target console.

## Main risks

| Risk | Why it matters | Response |
|---|---|---|
| No known maintained Orbis wxWidgets backend | GUI toolkit is the largest unknown | Prove a tiny sample before porting FileZilla |
| POSIX/API gaps | Orbis is not a general-purpose Linux environment | Add narrow platform shims and document unsupported calls |
| C++ runtime/ABI mismatch | Dependencies must use a compatible toolchain | Pin one toolchain and rebuild dependencies consistently |
| TLS/SSH dependencies | Secure protocols add porting work | Start with the smallest upstream-supported protocol set |
| Input model | Desktop UI assumes mouse and keyboard | Add controller navigation without replacing the UI |
| Storage/network access | Console APIs and paths differ | Validate file access and sockets in isolated tests |



## Current backend work (2026-12-15)

The first implementation slice is now committed:

- wxUniversal is selected for generic controls, following the wxWidgets new-port guidance.
- Orbis VideoOut framebuffer presentation and Pad polling are the intended native primitives.
- A platform-neutral DualShock input edge translator is implemented in `ps4/platform/wx_orbis/input_bridge.{h,cpp}`; its host unit test passes in CI.
- A native VideoOut renderer implementation is now present in `ps4/platform/wx_orbis/videoout_renderer.{h,cpp}`.
- A standalone diagnostic-screen entry point is present in `ps4/platform/wx_orbis/videoout_smoke.cpp`.

**The VideoOut implementation is source-complete but not yet build- or hardware-verified.** It follows the OpenOrbis graphics sample's direct-memory framebuffer and flip-event pattern. The next gate is compiling it with the OpenOrbis SDK, packaging the smoke test, and verifying display output on PS4. There is still no wxWindow/wxFrame implementation, wx event loop, wxWidgets sample, FileZilla executable, or PKG.

## Status and hardware test record

No wxWidgets PS4 sample, FileZilla executable, or PKG is currently verified. Record each future test with commit SHA, workflow run, artifact, console firmware, result, and logs.
