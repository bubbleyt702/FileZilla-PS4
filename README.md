# 🟥 FileZilla for PS4

<p align="center">
  <strong>Bringing the FileZilla desktop client to PlayStation 4 (Orbis OS)</strong><br>
  A native homebrew porting project — built with the OpenOrbis toolchain.
</p>

<p align="center">
  <img src="ps4/platform/wx_orbis/sce_sys/icon0.svg" alt="FileZilla icon" width="128">
</p>

---

## 🎯 Project goal

Port the **original FileZilla desktop client** to run natively on a jailbroken PS4. The intended app remains FileZilla with its wxWidgets interface and familiar file-transfer workflow.

The long-term goal is to connect from the PS4 to FTP, FTPS and SFTP servers hosted by a PC, phone or other compatible device.

## 🧪 Current status

<details>
  <summary><strong>SDL2 platform milestone — working on hardware</strong></summary>

  - ✅ SDL2 video initialization
  - ✅ SDL2 window and renderer creation
  - ✅ Continuous rendering on a PS4 Slim running firmware 12.52
  - ✅ User-confirmed launch without crashes
  - ✅ Initial local directory browser (read-only)
  - 🛠️ Controller navigation and on-console verification
  - ⏳ Remote FTP directory listing and transfer queue
  - ⏳ wxWidgets platform integration
  - ⏳ Upstream FileZilla source and dependency integration
</details>

> ⚠️ **Current scope:** The package now includes an SDL2-based, read-only local directory browser. Remote browsing, file operations, transfers, and the original wxWidgets FileZilla interface are not implemented yet.

## 🧭 Porting roadmap

| Stage | Work | Status |
|---|---|---|
| 1 | Establish stable native SDL2 rendering | ✅ Hardware-tested |
| 2 | Add local directory browsing and navigation | 🛠️ CI validation; hardware test pending |
| 3 | Add remote FTP listing and transfer queue | ⏳ Planned |
| 4 | Bring up wxWidgets on Orbis | ⏳ Planned |
| 5 | Integrate upstream FileZilla and dependencies | ⏳ Planned |

## 📦 Build

The project uses **GitHub Actions** and the **OpenOrbis PS4 Toolchain** to compile and package the current SDL2 local-browser milestone as a PS4 PKG.

1. Open the repository's **Actions** tab.
2. Select **Native SDL2 PS4 build and release**.
3. Run the workflow with **Run workflow**, or push a change to the configured source paths.
4. Download the generated **FileZilla.pkg** from the workflow artifacts or its GitHub Release.

## 🕹️ Target platform

- **Console:** PlayStation 4 (Orbis OS)
- **Test hardware:** PS4 Slim, firmware 12.52
- **Toolchain:** OpenOrbis
- **Graphics foundation:** SDL2
- **Build automation:** GitHub Actions
- **Package title:** FileZilla
- **Title ID:** FZPS40001

## 🖼️ App icon

The PS4 package uses the FileZilla brand mark as its application icon. The mark is sourced from the [Simple Icons FileZilla entry](https://simpleicons.org/?q=filezilla). FileZilla is a trademark of its respective owner; this community port is not an official or endorsed FileZilla release.

## 🤝 Contributing

Issues, reproducible test results and technically grounded porting work are welcome. Please distinguish CI build success from tests performed on an actual PS4.

---

<p align="center">
  <strong>🚧 Experimental homebrew project — the native FileZilla client is still being ported.</strong>
</p>
