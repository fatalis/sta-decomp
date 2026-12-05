#ifndef SIFDEV_H
#define SIFDEV_H

int sceAddDrv(void *drv);
int sceChdir(void *name);
int sceChstat(unsigned char *name, void *buf, int cbit);
int sceClose(int fd);
int sceDclose(unsigned int fd);
int sceDelDrv(void *name);
int sceDevctl(unsigned char *devname, int cmd, unsigned char *arg, unsigned int arglen, void *bufp,
        unsigned int buflen);
int sceDopen(void *dirname);
int sceDread(unsigned int fd, int buf);
int sceFormat(unsigned char *path, unsigned char *blkdevname, unsigned char *arg, int arglen);
int sceFsInit(void);
int sceFsReset(void);
void *sceFsSetIntrCallback(void (*func)(void *), void *arg);
int sceGetstat(unsigned char *name, void *buf);
int sceIoctl(int fd, int req, void *arg);
int sceIoctl2(
        unsigned int fd, int req, void *arg, unsigned int arglen, void *bufp, unsigned int buflen);
int sceLseek(int fd, int offset, int where);
long long sceLseek64(int fd, long long offset, int where);
int sceMkdir(char *name, int mode);
int sceMount(unsigned char *fsdevname, unsigned char *blkdevname, int flag, unsigned char *arg,
        int arglen);
int sceOpen(unsigned char *filename, int flag, ...);
int sceRead(int fd, void *buf, int nbyte);
int sceReadlink(unsigned char *path, void *buf, unsigned int bufsize);
int sceRemove(void *name);
int sceRename(unsigned char *oldname, unsigned char *newname);
int sceRmdir(void *name);
int sceSifAllocIopHeap(int size);
void *sceSifAllocSysMemory(int type, int size, void *addr);
int sceSifFreeIopHeap(int addr);
int sceSifFreeSysMemory(int addr);
int sceSifGetIopAddr(int addr, void *data, int type);
int sceSifInitIopHeap(void);
int sceSifIsAliveIop(void);
int sceSifLoadElf(void *name, int data);
int sceSifLoadElfPart(void *name, int section, int data);
int sceSifLoadFileReset(void);
int sceSifLoadIopHeap(char *filename, void *addr);
int sceSifLoadModule(void *filename, int args, int argp);
void sceSifLoadModuleBuffer(void *addr, int args, int argp);
int sceSifLoadStartModule(void *filename, int args, int argp, int result);
int sceSifLoadStartModuleBuffer(void *addr, int args, int argp, void *result);
unsigned int sceSifQueryBlockSize(void *addr);
unsigned int sceSifQueryBlockTopAddress(void *addr);
unsigned int sceSifQueryMaxFreeMemSize(void);
unsigned int sceSifQueryMemSize(void);
unsigned int sceSifQueryTotalFreeMemSize(void);
int sceSifRebootIop(const char *img);
int sceSifResetIop(char *arg, int mode);
int sceSifSearchModuleByAddress(const void *addr);
int sceSifSearchModuleByName(const char *modulename);
int sceSifSetIopAddr(int addr, void *data, int type);
int sceSifStopModule(int modid, int args, int argp, void *result);
int sceSifSyncIop(void);
int sceSifUnloadModule(int modid);
int sceSymlink(unsigned char *existing, unsigned char *newname);
int sceSync(unsigned char *path, int flag);
int sceUmount(void *fsdevname);
int sceWrite(int fd, void *buf, int nbyte);
#endif
