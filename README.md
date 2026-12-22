# OunceDVR | Security-Hardened Fork

Native Nintendo Switch 2 game and system capture for personal use, based on [calbeeb/OunceDVR](https://github.com/calbeeb/OunceDVR).

> [!WARNING]
> Hardware-validation candidate, not a stable or risk-free release. Do not install on a console until CI, artifact verification and a rollback plan are ready.

## Status

| Component | Status |
| --- | --- |
| Hardware | Nintendo Switch 2 (native AArch64) |
| Firmware | 23.0.1 (owner-provided; untested) |
| Homebrew environment | kaiHEN 20261201.1 (owner-provided; untested) |
| Transport | USB-C only; external LAN listeners disabled |
| Remote executable update mechanism | Removed from candidate source |
| Remote diagnostics download | Removed from candidate source |
| GitHub Actions native build | [See CI results per commit](https://github.com/yeenden/OunceDVR/actions) |
| Physical device validation | Pending |

## Changes in this fork

- Remove unauthenticated replacement of console executables and remote log/configuration reads.
- Bind TCP services to loopback and disable external Wi-Fi/LAN capture in the companion viewer pending authenticated transport.
- Require libusb for the validation client and limit decoder allocation sizes.
- Preserve configuration on failed writes and repair shutdown/initialization error reporting.
- Build native components and desktop clients in GitHub Actions, with source revisions, package versions and checksum files.
- Keep test artifacts separate from stable releases.

## Features under validation

- Native game H.264 capture.
- HOME menu tiled MJPEG capture.
- Stereo PCM audio capture over USB-C.
- Desktop viewer with bitrate, resolution and volume controls.
- Sleep/wake, dock/undock, connection recovery and plugin shutdown.

These are intended capabilities inherited from upstream, not verified test results.

## Builds

The hardware-validation branch runs separate native Switch 2 and desktop-client workflows. A green compile or artifact check does **not** establish hardware compatibility or a malware-free guarantee.

Download candidates only after reviewing the exact commit, package versions, checksums and test instructions. No public release is attached automatically.

See [hardware validation](docs/HARDWARE_VALIDATION.md), [audit findings](docs/SECURITY_AUDIT.md) and [security policy](SECURITY.md).

## Roadmap

- [x] Initial source review of high-risk device and desktop paths.
- [x] Draft removal of unauthenticated update and diagnostic endpoints.
- [x] Draft USB-only candidate and CI.
- [x] Trigger native and PC builds in GitHub Actions.
- [ ] Verify all CI jobs pass for the same candidate commit.
- [ ] Review dependencies and verify artifact contents.
- [ ] Collect physical Switch 2 results; resolve failures.
- [ ] Publish a hardware-validated release.
- [ ] Design and validate authenticated LAN streaming separately.

## Credits

Massive thanks to [rushinzz](https://github.com/rushinzz) for his work on improving the capture method, client, and hbloader/kaihen patches.

* **[exlaunch-ounce](https://github.com/ouncebrew/exlaunch-ounce)** (ouncebrew, GPLv2 License) - Switch 2 `subsdk9` hooking framework used by `ounce-subsdk/`, forked from **[exlaunch](https://github.com/shadowninja108/exlaunch)** (shadowninja108) and incorporating **oss-rtld** (Thog, ISC License).
* **[kaiHEN](https://github.com/ouncebrew/kaihen)** (kaiHEN contributors, GPLv2 License; `libkaihen` under ISC License) - Switch 2 homebrew & background plugin runtime (`libkaihen_plugin` / `libkaihen`) and Switch 1 subsdk loader template (`nx-subsdk/`).
* **[ounce-hbloader](https://github.com/ouncebrew/ounce-hbloader)** (ouncebrew & **[nx-hbloader](https://github.com/switchbrew/nx-hbloader)** Authors, ISC License) - Switch 2 homebrew loader forked in `hbloader-patched/`.
* **[libounce](https://github.com/ouncebrew/ounce-devkit)** (libounce contributors & libnx Authors, ISC License) - Switch 2 system service and kernel bindings (`libounce_core`).
* **[devkitPro](https://devkitpro.org/)** - `devkitA64` toolchain and `elf2nso` / `switch-tools`.
* **[SDL2](https://www.libsdl.org/)** (zlib License) - Cross-platform windowing, rendering, audio playback, and UI for `client/`.
* **[FFmpeg](https://ffmpeg.org/)** (`libavcodec`, `libavutil`, `libswscale`; LGPLv2.1+ / GPL depending on build configuration) - H.264 & MJPEG video decoding and scaling in `client/`, with Windows dependencies supplied by MSYS2 UCRT64.
* **[libusb](https://libusb.info/)** (`libusb-1.0`, LGPLv2.1 License) - Required USB-C capture transport in `client/`.
* **[SwitchBrew](https://switchbrew.org/)** - Horizon OS service documentation.

## License

* `stream-module/`, `stream-conf/`, and `client/` source code are licensed under the **MIT License** (see [LICENSE](LICENSE)). Prebuilt client releases bundle SDL2, FFmpeg, and libusb under their respective licenses.
* `ounce-subsdk/` is built on [exlaunch-ounce](https://github.com/ouncebrew/exlaunch-ounce) and is licensed under the **GNU General Public License v2.0** (see [ounce-subsdk/LICENSE](ounce-subsdk/LICENSE)).
* `nx-subsdk/` incorporates `crt0.s` and `attach.ld` from `kaihen/attach` (**GPL-2.0-only**) alongside MIT-licensed source (`s2_universal.c`), making the compiled module **GPLv2**.
* `kaihen-patched/` is licensed under the **GNU General Public License v2.0** (see [kaihen-patched/LICENSE](kaihen-patched/LICENSE)), with `libkaihen/` under the **ISC License**.
* `hbloader-patched/` is licensed under the **ISC License** (see [hbloader-patched/LICENSE.md](hbloader-patched/LICENSE.md)), with OunceDVR's additions (`s2_hbl_h264.{c,h}`) under the **MIT License**.