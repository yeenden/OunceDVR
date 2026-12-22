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
