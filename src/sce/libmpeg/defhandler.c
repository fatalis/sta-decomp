#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <libipu.h>

#ifdef __clang__
/* The handlers return whatever the tail call leaves in $v0, as retail does. */
#pragma clang diagnostic ignored "-Wreturn-type"
#endif

int _defStopDMA(sceMpeg *mp, void *cbdata, void *data) {
    sceIpuStopDMA(&mp->sys->dmaEnv);
}

int _defRestartDMA(sceMpeg *mp, void *cbdata, void *data) {
    sceIpuRestartDMA(&mp->sys->dmaEnv);
}
