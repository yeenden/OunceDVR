# Security policy

The hardware-validation branch is experimental. It is not a certification or a guarantee of safety.

- The initial candidate disables external LAN capture and removes unauthenticated file updates and remote diagnostic retrieval from its source.
- Do not install prebuilt upstream artifacts as part of this validation.
- Do not forward ports or expose the device to untrusted connections.
- Do not publish candidate binaries as stable before dependency review, CI and physical-device checks.
- Report suspected vulnerabilities privately through GitHub security advisories if enabled. Do not post exploit payloads or private logs in public issues.

For a supported build, consult the specific release's test record and exact source revision.
