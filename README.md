# FileZilla-PS4

A research and porting project to run the **original FileZilla desktop client natively on PlayStation 4 (Orbis OS)**.

This is not a reimplementation, web wrapper, Wine package, or SDL-based replacement UI. The goal is to preserve upstream FileZilla and its wxWidgets interface, adding only the platform integration required for Orbis and DualShock 4 operation.

## Target

- Console: jailbroken PlayStation 4 (initial hardware target: PS4 Slim, firmware 12.52)
- Runtime: native Orbis application
- Output goal: installable PS4 `.pkg`
- Build system: GitHub Actions
- Application: original FileZilla desktop client

## Non-negotiable requirements

1. Preserve the original FileZilla application and wxWidgets-based UI.
2. Do not substitute a custom SDL interface.
3. Do not use Wine, Linux, Orbis Web, or remote desktop as the runtime.
4. Pin upstream sources to explicit revisions.
5. Keep upstream changes separate from PS4-specific platform patches.
6. Do not call a build successful until its output has been installed and tested on real PS4 hardware.

## Current status

**Phase 0 — repository and feasibility groundwork.** No native PS4 build has been demonstrated yet.

The first engineering gate is a minimal wxWidgets GUI sample running as a native PS4 application. Until that gate passes, compiling all of FileZilla would be premature.

See [docs/PORTING_PLAN.md](docs/PORTING_PLAN.md) for the staged plan and known risks.

## Planned layout

```
.
├── .github/workflows/       # Reproducible CI workflows
├── docs/                    # Research, dependency matrix and test records
├── patches/
│   ├── wxwidgets/           # Orbis wxWidgets backend/platform patches
│   └── filezilla/           # Minimal FileZilla-specific Orbis patches
├── ps4/
│   ├── platform/            # Orbis entry point and platform glue
│   └── packaging/           # SFO, assets and PKG packaging
├── scripts/                 # Dependency/build/package scripts
└── third_party/             # Pinned upstream dependency references
```

## CI status

The initial GitHub Actions workflow validates repository scaffolding only. It does **not** produce a PS4 executable or PKG. Native compilation will be added after the toolchain, SDK/sysroot, and wxWidgets platform strategy are verified.

## Licensing

Before distributing a combined PS4 package, review the exact license obligations of the selected FileZilla revision and every bundled dependency. This repository does not imply endorsement by the FileZilla project.
