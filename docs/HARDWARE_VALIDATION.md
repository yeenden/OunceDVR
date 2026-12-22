# Hardware validation checklist (not run)

Target specified by the owner: Nintendo Switch 2, firmware 23.0.1, kaiHEN 20261201.1. USB-C only.

## Preconditions

- Review the exact GitHub commit, dependency revisions, build logs, package versions, licenses and SHA-256 manifest.
- Verify native and client CI pass. Inspect dependency vulnerabilities and scan individual released binaries, not only the outer zip.
- Confirm exact installed kaiHEN/loader compatibility with the patched dependencies. Never mix boot components from different versions.
- Prepare a verified backup of the original SD card and each replaced homebrew component. Confirm the known-good restore/reboot path separately. Do not flash or write NAND for the test.
- Keep the test console offline; use a validated candidate build and a trusted PC/cable.
- The artifact's SD layout is a staging output, not permission to overwrite every file. The acquisition-tool bootstrap is deliberately excluded from SD staging; do not change the acquisition tool. The archive still contains replacement loader components, so compatibility and restoration must be confirmed.

## Hardware checklist

| Test | Expected result | Evidence |
|---|---|---|
| Known-good environment baseline | Normal boots, HOME, games and hbmenu run | Pending |
| Candidate boot and rollback rehearsal | No new boot error; known-good restore works | Pending |
| Config app launch / status | Correct plugin state; local stop/restart acknowledged | Pending |
| USB enumeration | Correct device appears on trusted PC | Pending |
| First HOME capture | Valid video, no audio artifacts or console crash | Pending |
| Native Switch 2 title capture | Stable video/audio at conservative settings | Pending |
| Switch 1 compatibility title | Video/audio and title exit work | Pending |
| Homebrew capture | Homebrew loads and returns safely | Pending |
| Sleep/wake, dock/undock | Capture resumes or cleanly reconnects | Pending |
| Disconnect/reconnect 10 times | Successful recovery without accumulating failures | Pending |
| 30-minute sustained session, then 2-hour soak | No crash, memory growth, corruption or desync | Pending |
| LAN security | No externally reachable capture/control service | Pending |
| Failure/rollback | Recovery from candidate failure without data loss | Pending |

Record firmware, kaiHEN version, commit, hashes, client OS, title, observed result, logs and reproduction conditions. Stop testing if the device crashes repeatedly, overheats, reports storage errors or behaves unexpectedly. Even reviewed homebrew can fail on physical hardware.
