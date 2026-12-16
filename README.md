# FileZilla for PS4

Run the **original Windows FileZilla Client** on a jailbroken PS4 through the separately installed Orbis-Win / OrbisDesk Wine runtime.

## Current direction: Orbis-Wine

The main target is the real FileZilla desktop application, not a reimplementation. The PS4 uses the Orbis-Wine runtime for Windows compatibility; this repository supplies the FileZilla application bundle, launcher profile and controller input preset.

- Original FileZilla Windows x64 portable client.
- Orbis-Wine profile with GDI desktop rendering.
- DualShock 4 touchpad mapped as a mouse.
- FTP, FTPS and SFTP are intended protocol targets; each must be tested on the actual console.
- No duplicate Wine runtime is bundled.

## Build the setup bundle

1. Open the repository's **Actions** tab.
2. Run **FileZilla Orbis-Wine bundle** (or push a change under `wine-orbis/`).
3. Download the `FileZilla-Wine-Setup` artifact.
4. Follow [wine-orbis/README.md](wine-orbis/README.md).

The bundle contains the official FileZilla Windows x64 installer, extracted into a portable application folder, the Orbis-Win profile, the controller preset and a prefix preparation helper.

**Important:** this is a Wine setup bundle, not a standalone PS4 PKG. Orbis-Win / OrbisDesk is the PS4 app that provides Wine. The profile and a complete matching Wine prefix are installed into its data directory.

## Prefix requirement

Orbis-Win requires a complete Wine prefix generated with the same pinned Wine build as the runtime installed on the PS4. A random Wine, Proton or CrossOver prefix is not interchangeable. The official Orbis-Win guide explains the matching host build and the `pw_prefix.py push` procedure:

https://github.com/plastikman/orbis-win/blob/main/docs/INSTALLING-GAMES.md

The helper in `wine-orbis/prepare-prefix.sh` creates the FileZilla directory inside a matching prefix. The transfer step must use the Orbis-Win prefix tooling so its registry, CPU backend and symlink metadata are prepared for the console.

## Hardware status

- ✅ The earlier SDL2 diagnostic prototype launched on a PS4 Slim running firmware 12.52 without crashing (user-tested).
- 🛠️ Orbis-Wine FileZilla profile and bundle scaffolding added.
- ⏳ FileZilla startup under Wine not yet tested on the user's PS4.
- ⏳ Controller pointer, FTP, FTPS, SFTP and file transfers not yet hardware-verified.

Do not interpret a successful GitHub Actions bundle build as proof of PS4 compatibility.

## Legacy native prototype

The repository retains the earlier SDL2 local file manager and OpenOrbis experiments under `ps4/platform/wx_orbis/`. That prototype is a fallback and is **not** the original FileZilla client. The new Orbis-Wine route is the primary direction.

## Target

- Console: PS4 Slim, firmware 12.52 (user test target)
- Runtime: separately installed Orbis-Win / OrbisDesk
- Windows app: official FileZilla Client x64 portable build
- Repository: https://github.com/bubbleyt702/FileZilla-PS4

## Licensing

FileZilla is distributed under the GNU GPL. The setup workflow downloads the portable client from the FileZilla Project; this repository does not claim to be an official FileZilla release or to be endorsed by its developers.
