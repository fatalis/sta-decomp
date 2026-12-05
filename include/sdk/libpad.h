#ifndef LIBPAD_H
#define LIBPAD_H

int scePadEnd(void);
int scePadEnterPressMode(int port, int slot);
int scePadExitPressMode(int port, int slot);
int scePadGetButtonMask(int port, int slot);
void *scePadGetDmaStr(int port, int slot);
int scePadGetFrameCount(int port, int slot);
int scePadGetModVersion(void);
int scePadGetPortMax(void);
int scePadGetReqState(int port, int slot);
int scePadGetSlotMax(int port);
int scePadGetState(int port, int slot);
int scePadInfoAct(int port, int slot, int actno, int term);
int scePadInfoComb(int port, int slot, int listno, int offs);
int scePadInfoMode(int port, int slot, int term, int offs);
int scePadInfoPressMode(int port, int slot);
int scePadInit(int mode);
int scePadInit2(int mode);
int scePadPortClose(int port, int slot);
int scePadPortOpen(int port, int slot, void *addr);
int scePadRead(int port, int slot, void *rdata);
void scePadReqIntToStr(unsigned int state, char *str);
int scePadSetActAlign(int port, int slot, char *data);
int scePadSetActDirect(int port, int slot, unsigned char *data);
int scePadSetButtonInfo(int port, int slot, int info);
int scePadSetMainMode(int port, int slot, int offs, int lock);
int scePadSetReqState(int port, int slot, int state);
int scePadSetVrefParam(int port, int slot, void *data);
int scePadSetWarningLevel(int level);
void scePadStateIntToStr(unsigned int state, char *str);
#endif
