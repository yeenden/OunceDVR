# Security audit — initial fork review

Baseline: yeenden/OunceDVR cdcbd7279b24c0d6332e60de159b1f08e0bc8834.

## Confirmed findings in the baseline

- Critical: stream-module/source/main.c:609–696, 710–729, 890–936 allows unauthenticated binary replacement from reachable TCP peers. Four-byte format magic is not cryptographic verification. This is evidence of an unsafe capability, not evidence that the contributor intended harm.
- High: stream-module/source/main.c:710–729, 3089–3127, 3324–3373 binds network sockets on all IPv4 interfaces; audio and video streams begin without client authentication. Lines 823–857 expose logs and local configuration.
- Medium: stream-module/source/main.c:241–278 deletes existing settings before renaming the new file, ignores write/flush/rename errors, and clears dirty state regardless of success.
- Medium: client/OunceDVR.c:2622–2656 ignores close status, and Windows deletes the old configuration after an unsuccessful replacement attempt.
- Medium: client/99-ouncedvr.rules:7 sets world-readable/writable USB access.
- Medium: .github/workflows/build-client.yml:38–47 obtains a floating FFmpeg binary zip without a pinned digest; dependency binaries are not independently established safe.
- Build coverage: the baseline has just one workflow, for desktop clients. No OunceDVR hardware test report, firmware-specific matrix, or native build result was included in the snapshot.
- Packaging: baseline root Makefile:63 stages bootstrap.bin under the SD-card layout, while the pinned kaiHEN README explicitly says bootstrap.bin is an acquisition-tool input and does not go on the SD card. The candidate removes this staging step and rejects bootstrap.bin in the SD layout. Compatibility of the remaining replacement loader files still needs hardware validation.
- Pinned dependencies were downloaded at kaihen-patched fab60ddb14cc29d56037f5c51b6d0ee1303f0772 and hbloader-patched 76187473d51aa4cdd57ed5d75b750c4ec0c27937. Their loader and service surfaces require further review.

## Scope and limitations

Static source inspection only. No original executable was executed. No active exploit, console network probe, physical hardware test or antivirus verdict was produced. No claim that malware has been ruled out. Dependency-version security review remains necessary; building from source is necessary but insufficient. A successful compile is not proof of hardware behavior.

## Additional USB-only hardening (candidate, pending CI)

- Remove the desktop TCP connection implementation and disable the native TCP audio/video listener startup; retain loopback-only PING/QUIT control.
- Validate complete video and PCM packet headers and delta layouts before decoding, including geometry, lengths, record counts, and destination bounds.
- Convert BGRA via padded scratch storage rather than writing directly into a canvas subregion; reset codecs at reconnection.
- Gate desktop packaging on protocol and viewer decoder sanitizer tests. Synthetic packet tests do not establish exhaustive coverage, and linked package libraries are not individually sanitizer-instrumented.
- Record each bundled Windows DLL's SHA-256 and installed MSYS2 package ownership after comparing bytes; record viewer PE imports and prohibit direct outbound socket connection imports. This does not establish absence of malware or vulnerabilities within dependencies, including transitive libraries.
- Independent binary scanning, dependency vulnerability review, loader compatibility and physical USB testing are still required. No risk-free installation claim.

## Independent artifact inspection (candidate 0176430)

- Verified the GitHub artifact SHA-256 and inner ZIP SHA-256 for the exact native and Windows artifacts. Independently verified each of the 10 native staging-file hashes and all 85 Windows DLL hashes against their packaged inventory (64 distinct packages). These checks establish integrity relative to the CI outputs, not trustworthiness of their contents.
- Inspected the viewer's PE import table: no direct socket creation/connection/name-resolution imports; Winsock startup/cleanup remain. The linked DLLs are not all restricted to USB behavior.
- Found a Windows packaging defect despite green CI: the SDL2 shim was bundled, but its dynamically loaded SDL3.dll was absent. The SDL3 package was present in the runner inventory. The updated build explicitly bundles SDL3 and resolves its dependencies, verifies its package bytes, and tests actual viewer decoder code with only shipped DLLs and Windows system PATH. This new candidate remains unverified until CI succeeds.
- A Microsoft Defender custom scan is attempted when the runner has an enabled scanner and current signatures; an unavailable scan is explicitly recorded as NOT RUN. Nonzero scan results fail packaging. This is not a full malware certification. Native NSO/NRO binaries are not covered by Defender's Windows scan, and the native loader dependency review and hardware validation are still required.
