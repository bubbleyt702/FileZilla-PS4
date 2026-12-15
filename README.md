# FileZilla-PS4

A research and porting project to run the **original FileZilla desktop client natively on PlayStation 4 (Orbis OS)**.

The target remains the original FileZilla application and its wxWidgets interface. SDL2 is now being used for the first PS4 graphics/input diagnostic gate; it is not a replacement FileZilla UI.

## Target

- Console: jailbroken PlayStation 4 (initial hardware target: PS4 Slim, firmware 12.52)
- Runtime: native Orbis application
- Output goal: installable PS4 `.pkg`
- Build system: GitHub Actions
- Application goal: original FileZilla desktop client

## Current diagnostic stage

The current SDL2 package is only a renderer/startup test. It initializes SDL video, creates a window and renderer, and continuously draws a test pattern. Joystick initialization is optional and isolated from video startup.

The previous direct VideoOut smoke test crashed on hardware and is no longer used by the active build. The SDL2 test still needs to be installed and tested on a PS4. A successful CI build alone does not prove runtime compatibility.

## Porting direction

1. Establish a stable SDL2 video and input layer on Orbis.
2. Bring up the wxWidgets platform integration using that proven layer where technically appropriate.
3. Integrate the pinned upstream FileZilla source and its dependencies.
4. Build and validate the complete native PKG on real PS4 hardware.

The actual FileZilla client is not yet included in this diagnostic package.
