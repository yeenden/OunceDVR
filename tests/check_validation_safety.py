"""Fail-closed source checks for the initial USB-only validation branch.
These are targeted regression checks, not a general malware scanner.
"""
from pathlib import Path
root = Path(__file__).resolve().parents[1]
plugin = (root / "stream-module/source/main.c").read_text()
client = (root / "client/OunceDVR.c").read_text()
for removed in ("tcp_recv_file_atomic", "PUTNSO", "PUTHBL", "PUTATTACH",
                "PUTSUBSDK", "GETINI", "GETLOG", "GETGAMELOG", "GETHBLLOG",
                "INADDR_ANY"):
    assert removed not in plugin, f"Removed unsafe functionality returned: {removed}"
assert "addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);" in plugin
assert "if (!line_complete)" in plugin
assert "LAN capture disabled" in client and "if (!usb_mode)" in client
assert 'd->ctx->max_pixels =' in client
assert 'MODE="0660"' in (root / "client/70-ouncedvr.rules").read_text()
assert "ffmpeg-master-latest" not in (root / ".github/workflows/build-client.yml").read_text()
assert "if (port != S2_CTRL_PORT) return -1;" in plugin
assert "s2_spawn_thread(&usb_aud_thr, usb_audio_thread_main" in plugin
assert "s2_video_payload_valid(" in client
assert "getaddrinfo(" not in client and "socket(" not in client.replace("closesocket(", "")
print("PASS: targeted USB-only source safety checks")
