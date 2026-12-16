# FileZilla on PS4 via Orbis-Wine

This is the first FileZilla integration for the existing Orbis-Win / OrbisDesk Wine runtime. It launches the **original Windows FileZilla Client**; it does not recreate the interface in SDL2.

## Architecture

- Orbis-Win supplies Wine and the PS4 display, input, audio and networking integration.
- `profiles/filezilla.profile` tells its launcher which executable to start. Its working directory is set to `Z:\\data`, so FileZilla should open its local pane at the PS4 `/data` directory (Wine's standard `Z:` mapping points to the host root).
- `input/filezilla.input` maps the DualShock 4 touchpad to a mouse.
- FileZilla's official Windows 64-bit portable ZIP supplies the original application and its bundled dependencies.
- The prefix is a separate, complete Wine Windows environment named `filezilla`.

Do not package another copy of Wine or overwrite the Orbis-Win installation. The profile and prefix are data consumed by the installed runtime.

## Build the setup bundle

Run the **FileZilla Orbis-Wine bundle** workflow from the repository's Actions tab. It downloads the pinned official FileZilla portable archive and creates the `FileZilla-Wine-Setup.zip` artifact. The artifact contains the portable application archive, profile, input preset and prefix preparation helper.

The workflow does not claim to produce a standalone PS4 PKG. Orbis-Win is the runtime application.

## Prefix requirement

Orbis-Win requires a complete Wine prefix made with the same pinned Wine build as the PS4 runtime. A random Windows Wine/Proton prefix is not interchangeable. The prefix contains Wine's registry and Windows DLLs as well as FileZilla.

The helper `prepare-prefix.sh` creates the prefix and copies FileZilla into:

`drive_c/Apps/FileZilla/filezilla.exe`

Run it with the matching host Wine binary:

```bash
bash prepare-prefix.sh FileZilla-Wine-Setup.zip /path/to/matching/wine /path/to/library/prefixes/filezilla
```

The resulting directory must be transferred using the matching Orbis-Win / prospero-win prefix tooling, including its `wowprospero.dll` CPU backend. Follow the official [Orbis-Win installing-games guide](https://github.com/plastikman/orbis-win/blob/main/docs/INSTALLING-GAMES.md); its `pw_prefix.py push` procedure handles the console-specific registry and symlink conversion. Do not upload a Wine prefix as an ordinary folder with a generic FTP client.

## Install the profile

With Orbis-Win installed and started once, its data root is normally `/data/prospero-win/`.

Copy:

- `profiles/filezilla.profile` to `/data/prospero-win/profiles/filezilla.profile`
- `input/filezilla.input` to `/data/prospero-win/input/filezilla.input`
- the completed prefix to `/data/prospero-win/prefixes/filezilla/`

The profile is intentionally separate from the Wine runtime package. Start Orbis-Win and select **FileZilla** in its launcher. The profile now starts the process in `Z:\\data` instead of the app's installation folder. If FileZilla has already saved a previous local-directory preference, that saved preference may take priority; navigate to `Z:\\data` once and let FileZilla save it.

## First test sequence

1. Confirm FileZilla opens and the two-pane interface renders.
2. Test controller pointer movement and clicking with the touchpad.
3. Test a local FTP connection first.
4. Test FTPS and SFTP separately after basic FTP works.
5. Test directory listing, upload, download, rename and reconnect.

A successful GitHub bundle build is not proof that FileZilla runs on PS4. The profile and app still require hardware testing on the target console.

## Compatibility notes

FileZilla is a desktop wxWidgets application. The Orbis-Wine profile uses GDI rendering and mouse/keyboard input. The original interface and protocol implementation remain upstream FileZilla; compatibility depends on the exact Orbis-Wine build and its networking, TLS and SFTP support.
