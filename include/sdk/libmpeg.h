#ifndef LIBMPEG_H
#define LIBMPEG_H

typedef struct {
    int width;
    int height;
    int frameCount;
    long long pts;
    long long dts;
    long long flags;
    long long pts2nd;
    long long dts2nd;
    long long flags2nd;
    struct MpegSys *sys;
} sceMpeg;

typedef struct {
    int type;
    unsigned char *header;
    unsigned char *data;
    unsigned int len;
    long long pts;
    long long dts;
} sceMpegCbDataStr;

typedef struct {
    int type;
    long long pts;
    long long dts;
} sceMpegCbDataTimeStamp;

typedef int (*sceMpegCallback)(sceMpeg *mp, void *cbdata, void *anyData);

void sceMpegAddBs(sceMpeg *mp, int data, int size);
sceMpegCallback sceMpegAddCallback(sceMpeg *mp, int type, sceMpegCallback callback, void *anyData);
int sceMpegAddStrCallback(sceMpeg *mp, int type, int ch, sceMpegCallback callback, void *anyData);
int sceMpegClearRefBuff(sceMpeg *mp);
int sceMpegCreate(sceMpeg *mp, void *work_area, int work_area_size);
int sceMpegDelete(sceMpeg *mp);
int sceMpegDemuxPss(sceMpeg *mp, void *pss, int pss_size);
int sceMpegDemuxPssRing(sceMpeg *mp, void *pss, int pss_size, void *ring, int ring_size);
int *sceMpegDispCenterOffX(sceMpeg *mp);
int *sceMpegDispCenterOffY(sceMpeg *mp);
int sceMpegDispHeight(sceMpeg *mp);
int sceMpegDispWidth(sceMpeg *mp);
void sceMpegGetDecodeMode(sceMpeg *mp, int *ni, int *np, int *nb);
int sceMpegGetPicture(sceMpeg *mp, void *rgb32, int mbcount);
int sceMpegGetPictureRAW8(sceMpeg *mp, void *raw8, int mbcount, int a3);
int sceMpegGetPictureRAW8xy(sceMpeg *mp, void *raw8, int mbw, int mbh);
void sceMpegInit(void);
int sceMpegIsEnd(sceMpeg *mp);
int sceMpegIsRefBuffEmpty(sceMpeg *mp);
void sceMpegReset(sceMpeg *mp);
void sceMpegResetDefaultPtsGap(sceMpeg *mp);
void sceMpegSetDecodeMode(sceMpeg *mp, int ni, int np, int nb);
void sceMpegSetDefaultPtsGap(sceMpeg *mp, long long gap);
void sceMpegSetImageBuff(sceMpeg *mp, int buff);
#endif
