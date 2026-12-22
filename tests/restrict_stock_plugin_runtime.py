"""Patch only the privately linked stock plugin runtime, never the installed loader."""
from pathlib import Path
import sys
path = Path(sys.argv[1])
original = path.read_text()
old = '''    smAddOverrideHandle(smEncodeName("sm:"), g_received.sm_session);
    smAddOverrideHandle(smEncodeName("fsp-srv"), g_received.fs_root);
    return smInitialize();'''
new = '''    // Phase 1: discard the *clone* of the filesystem root supplied by
    // the stock bootstrap. Do not register any filesystem service override.
    // Abort plugin initialization if the handle cannot be closed.
    if (g_received.fs_root == INVALID_HANDLE)
        return MAKERESULT(Module_Libnx, LibnxError_BadInput);
    Result rc = svcCloseHandle(g_received.fs_root);
    if (R_FAILED(rc))
        return rc;
    g_received.fs_root = INVALID_HANDLE;
    smAddOverrideHandle(smEncodeName("sm:"), g_received.sm_session);
    return smInitialize();'''
if original.count(old) != 1:
    raise SystemExit("Stock plugin runtime does not match expected reviewed initialization")
updated = original.replace(old, new)
if 'smAddOverrideHandle(smEncodeName("fsp-srv")' in updated:
    raise SystemExit("Filesystem override still present")
path.write_text(updated)
print("PASS: restricted stock plugin runtime closes inherited filesystem root before SM installation")
