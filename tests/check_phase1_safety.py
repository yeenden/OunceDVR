"""Phase 1 source and packaging gate. Targeted checks, not a capability sandbox."""
from pathlib import Path
import re
import sys

root = Path(__file__).resolve().parents[1]
plugin = root / "stream-module" / "source"
main = (plugin / "main.c").read_text()
def require(condition, message):
    if not condition:
        raise SystemExit(message)

for path in plugin.rglob("*"):
    if path.suffix not in (".h", ".c", ".cpp"):
        continue
    src = path.read_text()
    for pattern in (
        r"\b(?:fopen|freopen|fwrite|fprintf|vfprintf|mkdir|remove|rename|unlink|truncate)\s*\(",
        r"\bfs(?:Initialize|Exit|Open\w*|Mount\w*|Fs\w+|Storage\w+|File\w+|dev\w+)\s*\(",
        r'"(?:sdmc:|bis:|nand:|fsp-srv|fsp-ldr|fsp-pr)[^"]*"',
        r"\b(?:henGetFilesystemRoot|henGetFilesystemProcess)\s*\(",
    ):
        require(not re.search(pattern, src), f"Forbidden storage operation in {path}: {pattern}")
startup = main[main.index("static void run_stream_server(void) {"):]
for call in ("socketInitialize(", ", ctrl_thread_main,", "usb_audio_thread_main,", "s2_relay_start(", "pluginRuntimeInitializeWithService(", "s2_load_settings_ini("):
    require(call not in startup, f"Forbidden phase-1 startup call: {call}")
require("pluginRuntimeInitialize(&ready)" in startup, "Expected stock no-service startup missing")
require("s2_usb_restart_session((flags & S2_USB_FLAG_VIDEO) != 0u, false);" in main, "Audio must remain disabled")
for removed in ("PUTNSO", "PUTHBL", "PUTATTACH", "PUTSUBSDK", "GETINI", "GETLOG", "GETGAMELOG", "GETHBLLOG", "INADDR_ANY"):
    require(removed not in main, f"Removed unsafe functionality returned: {removed}")
require("g_mjpeg_720p       = true" in main and "bool want_720 = true;" in main, "720p phase-1 limit missing")
for path in ("source/storage_guard.c", "source/storage_guard.h"):
    require((root / "stream-module" / path).is_file(), f"Missing service guard {path}")
if len(sys.argv) == 2:
    sd = Path(sys.argv[1])
    files = sorted(str(p.relative_to(sd)) for p in sd.rglob("*") if p.is_file())
    require(files == ["kaihen/plugins/OunceDVR-Phase1.nso"], f"Unexpected SD staging contents: {files}")
    require((sd / files[0]).read_bytes()[:4] == b"NSO0", "Expected NSO0 plugin")
print("PASS: phase-1 source/storage gates and (if supplied) plugin-only staging layout")
