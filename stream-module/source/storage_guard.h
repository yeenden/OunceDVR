// SPDX-License-Identifier: MIT
#pragma once
#include <stdbool.h>
#include <string.h>

/* Fixed-width service names: reject all unknown services, including filesystem,
 * save-data, content management, device-setting and raw storage services.
 * No mutable allowlist and no prefix matching. Phase 1 is video-only. */
static inline bool s2_phase1_service_allowed(const char name[8]) {
    static const char allowed[][8] = {"usb:ds", "gsv:t"};
    if (!name) return false;
    for (unsigned i = 0; i < sizeof(allowed) / sizeof(allowed[0]); ++i)
        if (memcmp(name, allowed[i], 8) == 0) return true;
    return false;
}
