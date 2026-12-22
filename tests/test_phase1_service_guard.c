// SPDX-License-Identifier: MIT
#include <assert.h>
#include <stdio.h>
#include "../stream-module/source/storage_guard.h"
int main(void) {
    const char permitted[][8] = {"usb:ds", "gsv:t"};
    const char denied[][8] = {"fsp-srv", "fsp-ldr", "fsp-pr", "ncm", "set:sys", "spl:", "ns:am2", "auddmg:u", "audsmx:u", "bsd:u", "nifm:u", "usb:dsX", "gsv:tX", "", {'u','s','b',':','d','s',0,1}};
    for (unsigned i=0; i < sizeof(permitted)/sizeof(permitted[0]); ++i) assert(s2_phase1_service_allowed(permitted[i]));
    for (unsigned i=0; i < sizeof(denied)/sizeof(denied[0]); ++i) assert(!s2_phase1_service_allowed(denied[i]));
    assert(!s2_phase1_service_allowed(NULL));
    puts("PASS: exact service allowlist; storage, settings, network, audio and unknown services denied");
    return 0;
}
