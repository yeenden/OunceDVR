// SPDX-License-Identifier: MIT
#include <switch.h>
#include "storage_guard.h"

_Static_assert(sizeof(SmServiceName) == 8, "unexpected service-name ABI");

Result __real_smGetServiceOriginal(Handle*, SmServiceName);
Result __real_smGetServiceWrapper(Service*, SmServiceName);

Result __wrap_smGetServiceOriginal(Handle* out, SmServiceName name) {
    if (!out || !s2_phase1_service_allowed(name.name)) {
        if (out) *out = INVALID_HANDLE;
        return MAKERESULT(Module_Libnx, LibnxError_BadInput);
    }
    return __real_smGetServiceOriginal(out, name);
}

Result __wrap_smGetServiceWrapper(Service* out, SmServiceName name) {
    if (!out || !s2_phase1_service_allowed(name.name)) {
        if (out) memset(out, 0, sizeof(*out));
        return MAKERESULT(Module_Libnx, LibnxError_BadInput);
    }
    return __real_smGetServiceWrapper(out, name);
}
