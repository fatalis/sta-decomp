/* KFIV: not in ICO. libcdvd.a: sceCdBreak and sceCdReadClock (derived names), the two
 * members-worth of code at 0x0022f538 between cdvd015 and cdvd047. This
 * build's archive has no sceCdStatus here (ICO's libcdvd_267388 has one).
 * STA: this game links sceCdReadClock alone (no sceCdBreak). */
#include <eekernel.h>
#include <stdio.h>
#include <sifrpc.h>
#include <libcdvd_internal.h>
#include <libcdvd.h>

int sceCdReadClock(sceCdCLOCK *rtc) {
    int *p;
    int v;

    if (_sceCd_scmd_prechk(0xF) == 0) {
        return 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("Libcdvd call Clock read 1\n");
    }
    p = _sceCd_scmdrdata;
    if (sceSifCallRpc(&_sceCd_cd_scmd, 1, 0, 0, 0, p, 0x10, 0, 0) < 0) {
        SignalSema(*(volatile int *)&_sceCd_scmd_semid);
        return 0;
    }
    *rtc = *(sceCdCLOCK *)((int)(p + 1) | 0x20000000);
    if (SCE_CD_debug > 0) {
        scePrintf("Libcdvd call Clock read 2\n");
    }
    v = *(int *)((int)p | 0x20000000);
    SignalSema(*(volatile int *)&_sceCd_scmd_semid);
    return v;
}
