# Phase 1: limited HOME-menu USB capture (NOT a stable release)

Target: existing kaiHEN 20261201 (identified by the HEN binary matching the official 20261201 release), firmware 23.0.1. The bundled CivSwitchFS distribution and generated packaging files need their own provenance check. No patched boot or game-loader binaries are in this candidate. The original approved Windows client a3214046 is compatible with the USB protocol; its normal GUI startup was tested in a fresh Windows runner (run 51087258203). Independent dependency review remains incomplete.

## Safety scope

- Package only `kaihen/plugins/OunceDVR-Phase1.nso`; no config NRO, injected game modules, RO, HEN, game loader, attach or bootstrap.
- Compile against the stock kaiHEN 20261201 release source revision 75a072bef5a611182dba22a8612d200f64edc55f.
- Privately link a restricted plugin runtime: discard the inherited FS root clone, fail startup if closing it fails, and never install an FS override.
- Link service lookup wrappers permitting only exact fixed-width USB device and video capture service names. Reject all other direct service lookups. Do not initialize the FS, create files, persist configuration, or write persistent diagnostics.
- No TCP listener, LAN media, local commands or relay service starts; no audio, no in-game H.264. Start HOME USB video at 720p only. Settings are volatile. Disconnecting the cable or stopping capture stops the USB session.
- This is defense in depth, NOT a kernel-enforced sandbox. kaiHEN has privileged access; a bug, raw IPC, the OS, other existing modules or a compromised dependency can still cause harm. The stock bootstrap may update its plugin-status file on SD. No claim that NAND writes are impossible.

## Preconditions before physically testing

1. Use the unchanged known-good stock environment. Verify the existing loader file hashes and a normal power-off/restart; do not modify acquisition tools, firmware, partitions, any NAND content or loader files.
2. Verify all candidate artifact hashes and that only the phase-1 plugin is staged. Ensure no older OunceDVR plugin is installed. Leave existing files untouched.
3. Confirm recovery: power off completely using the known-good procedure; remove only the added phase-1 NSO from the SD card and return to normal boot. Keep a verified original backup disconnected from the test PC. An SD backup cannot repair damage to internal storage.
4. Keep console offline and PC isolated (no unnecessary storage or network). If unsure about the known-good recovery path, stop.

## Initial acceptance criteria

- Baseline: original setup boots normally before modification.
- Additive plugin-only startup: no new boot error, HOME loads; stop if abnormal.
- USB enumeration on trusted PC, then a brief HOME-only video capture (720p); no game launch or audio expected.
- Close viewer, disconnect USB, shut down normally, remove only the test plugin, and verify the known-good baseline again.
- Stop immediately on console crash, storage errors, unexpected system behavior or antivirus warning. Do not repeat crash loops.
- Do not proceed to native game or homebrew capture until stage 1 returns to baseline and additional loader and binary review is completed.
