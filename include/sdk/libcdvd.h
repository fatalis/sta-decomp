#ifndef LIBCDVD_H
#define LIBCDVD_H

typedef struct {
    unsigned char trycount;
    unsigned char spindlctrl;
    unsigned char datapattern;
    unsigned char pad;
} sceCdRMode;

typedef struct sceCdlFILE {
    unsigned int lsn;
    unsigned int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
} sceCdlFILE;

typedef struct {
    unsigned char stat;
    unsigned char second;
    unsigned char minute;
    unsigned char hour;
    unsigned char pad;
    unsigned char day;
    unsigned char month;
    unsigned char year;
} sceCdCLOCK;

int sceCdCallback(int func);
void sceCdDelayThread(unsigned short ticks);
int sceCdDiskReady(int mode);
int sceCdGetError(void);
int sceCdInit(int init_mode);
int sceCdInitEeCB(int priority, void *stack, int stack_size);
int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer);
int sceCdMmode(int media);
int sceCdNcmdDiskReady(void);
int sceCdPOffCallback(int func, int arg);
int sceCdRead(int lsn, int sectors, void *buf, sceCdRMode *mode);
int sceCdReadClock(sceCdCLOCK *rtc);
int sceCdSearchFile(sceCdlFILE *fp, const char *name);
int sceCdStInit(int bufmax, int bankmax, void *buf);
int sceCdStPause(void);
int sceCdStRead(int sectors, void *buf, int mode, int *err);
int sceCdStResume(void);
int sceCdStSeek(int lsn);
int sceCdStSeekF(int lsn);
int sceCdStStart(int lsn, sceCdRMode *mode);
int sceCdStStat(void);
int sceCdStStop(void);
int sceCdStream(int lsn, int sectors, void *buf, int cmd, sceCdRMode *mode);
int sceCdSync(int mode);
int sceCdSyncS(int mode);
#endif
