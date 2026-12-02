#include "game/core.h"
#include "sdk/stdio.h"
#include "sdk/sifdev.h"
#include "sdk/libcdvd.h"

s32 MovieFile_Read(MovieStrFile *f, void *buf, s32 size, u32 lsn) {
    u32 err;
    sceCdRMode mode;
    s32 len;

    if (f->is_on_cd != 0) {
        do {
            len = sceCdStRead(size >> 11, buf, 1, &err);
            if (err != 0) {
                printf("sceCdStRead Error count=%d err=%d\n", len, err);
                if (err == 1) {
                    printf("sceCdStStop\n");
                    while (!sceCdStStop() != 0) {
                    }
                    mode.trycount = 0;
                    mode.spindlctrl = 0;
                    mode.datapattern = 0;
                    while (!sceCdStStart(lsn, &mode) != 0) {
                    }
                } else {
                    printf("sceCdDiskReady...\n");
                    sceCdDiskReady(0);
                    printf("sceCdStSeek... lsn=%d\n", lsn);
                    while (!sceCdStSeek(lsn) != 0) {
                    }
                    printf("retry...\n");
                }
            }
        } while (err != 0);
        len <<= 11;
    } else {
        do {
            len = sceRead(f->fd, buf, size);
            if (len < 0) {
                printf("read error retry %d\n", len);
            }
        } while (len < 0);
    }
    return len;
}
