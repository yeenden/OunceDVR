"""Validate expected artifact presence and basic container magic, not runtime safety."""
import sys
from pathlib import Path

root = Path(sys.argv[1])
nso = [
    "kaihen/bin/hen/main", "kaihen/bin/ro/main", "kaihen/bin/game/main",
    "kaihen/bin/attach/subsdk", "kaihen/plugins/OunceDVR.nso",
    "kaihen/subsdks/ouncedvr-Native_subsdk.nso",
    "kaihen/subsdks-sw1/ouncedvr-NX_subsdk.nso",
]
for rel in nso:
    p = root / rel
    assert p.is_file() and p.stat().st_size >= 0x100, f"Missing/truncated {rel}"
    assert p.read_bytes()[:4] == b"NSO0", f"Unexpected NSO magic: {rel}"
assert not list(root.rglob("bootstrap.bin")), "Acquisition-tool bootstrap must not appear in the SD-card staging layout"
p = root / "switch/OunceDVR/OunceDVR.nro"
assert p.is_file() and p.stat().st_size >= 0x80, "Missing/truncated configuration application"
assert p.read_bytes()[0x10:0x14] in (b"OUN0", b"NRO0"), "Unexpected NRO magic"
print("PASS: expected console artifacts present with plausible headers")
