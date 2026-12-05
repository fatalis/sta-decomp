#ifndef LIBMC_H
#define LIBMC_H

typedef struct {
    unsigned char Resv2;
    unsigned char Sec;
    unsigned char Min;
    unsigned char Hour;
    unsigned char Day;
    unsigned char Month;
    unsigned short Year;
} sceMcStDateTime;

typedef struct {
    sceMcStDateTime _Create;
    sceMcStDateTime _Modify;
    unsigned int FileSizeByte;
    unsigned short AttrFile;
    unsigned short Reserve1;
    unsigned int Reserve2;
    unsigned int PdaAplNo;
    unsigned char EntryName[32];
} sceMcTblGetDir;

typedef struct {
    unsigned char Head[4];
    unsigned short Reserv1;
    unsigned short OffsLF;
    unsigned int Reserv2;
    unsigned int TransRate;
    int BgColor[4][4];
    float LightDir[3][4];
    float LightColor[3][4];
    float Ambient[4];
    unsigned char TitleName[68];
    unsigned char FnameView[64];
    unsigned char FnameCopy[64];
    unsigned char FnameDel[64];
    unsigned char Reserve3[512];
} sceMcIconSys;

int sceMcChangeThreadPriority(int level);
int sceMcChdir(int port, int slot, char *newDir, char *currentDir);
int sceMcClose(int fd);
int sceMcDelete(int port, int slot, char *name);
int sceMcEnd(void);
int sceMcFlush(int fd);
int sceMcFormat(int port, int slot);
int sceMcGetDir(int port, int slot, char *name, int mode, int maxent, sceMcTblGetDir *table);
int sceMcGetEntSpace(int port, int slot, char *path);
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format);
int sceMcGetSlotMax(int port);
int sceMcInit(void);
int sceMcMkdir(int port, int slot, char *name);
int sceMcOpen(int port, int slot, char *name, int mode);
int sceMcRead(int fd, void *buff, int size);
int sceMcRename(int port, int slot, char *oldname, char *newname);
int sceMcSeek(int fd, int offset, int mode);
int sceMcSetFileInfo(int port, int slot, char *name, void *info, int valid);
int sceMcSync(int mode, int *cmd, int *result);
int sceMcUnformat(int port, int slot);
int sceMcWrite(int fd, void *buff, int size);
#endif
