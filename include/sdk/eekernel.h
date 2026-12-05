#ifndef EEKERNEL_H
#define EEKERNEL_H

#include "sdk/ee_builtins.h"

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

struct ThreadParam {
    int status;
    void (*entry)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
};

int AddDmacHandler(int channel, int (*handler)(int channel), int next);
int AddIntcHandler(int cause, int (*handler)(int cause), int next);
int CancelWakeupThread(int id);
int ChangeThreadPriority(int id, int priority);
int CreateSema(struct SemaParam *param);
int CreateThread(struct ThreadParam *param);
int DIntr(void);
int DeleteSema(int sema);
int DeleteThread(int id);
int DisableDmac(int channel);
int DisableIntc(int cause);
int EIntr(void);
int EnableDmac(int channel);
int EnableIntc(int cause);
void ExecOSD(int argc, char **argv);
int ExecPS2(void *entry, void *gp, int argc, char **argv);
void Exit(int status);
void ExitDeleteThread(void);
void ExitThread(void);
int ExpandScratchPad(unsigned int page);
void FlushCache(int operation);
int GetMemorySize(void);
void GetOsdConfigParam(void *param);
int GetTLBEntry(unsigned int index, int *pagemask, int *hi, int *lo0, int *lo1);
int GetThreadId(void);
unsigned long GsGetIMR(void);
unsigned long GsPutIMR(unsigned long imr);
void LoadExecPS2(const char *name, int argc, char **argv);
int PollSema(int sema);
int ProbeTLBEntry(int hi, int *pagemask, int *lo0, int *lo1);
int PutTLBEntry(int pagemask, int hi, int lo0, int lo1);
int ReferSemaStatus(int sema, struct SemaParam *info);
int ReferThreadStatus(int id, struct ThreadParam *info);
int RemoveDmacHandler(int channel, int id);
int RemoveIntcHandler(int cause, int id);
int ResumeThread(int id);
int RotateThreadReadyQueue(int priority);
int SetAlarm(
        unsigned short time, void (*handler)(int id, unsigned short time, void *arg), void *arg);
void SetGsCrt(short interlace, short omode, short ffmd);
void SetOsdConfigParam(void *param);
int SetTLBEntry(unsigned int index, int pagemask, int hi, int lo0, int lo1);
void SetVCommonHandler(int cause, void *handler);
void SetVSyncFlag(unsigned int *flag, unsigned long *csr);
void SetVTLBRefillHandler(int cause, void *handler);
int SignalSema(int sema);
int SleepThread(void);
int StartThread(int id, void *arg);
int SuspendThread(int id);
void SyncDCache(void *start, void *end);
int TerminateThread(int id);
void VSync(void);
long long VSync2(void);
int WaitSema(int sema);
int WakeupThread(int id);
int _DisableDmac(int channel);
int _DisableIntc(int cause);
int _EnableDmac(int channel);
int _EnableIntc(int cause);
int _iDisableDmac(int channel);
int _iDisableIntc(int cause);
int _iEnableDmac(int channel);
int _iEnableIntc(int cause);
int iDisableDmac(int channel);
int iDisableIntc(int cause);
int iEnableDmac(int channel);
int iEnableIntc(int cause);
int iGetTLBEntry(unsigned int index, int *pagemask, int *hi, int *lo0, int *lo1);
void iInvalidDCache(int start, int end);
int iProbeTLBEntry(int hi, int *pagemask, int *lo0, int *lo1);
int iPutTLBEntry(int pagemask, int hi, int lo0, int lo1);
int iRotateThreadReadyQueue(int priority);
int iSetTLBEntry(unsigned int index, int pagemask, int hi, int lo0, int lo1);
int iSignalSema(int sema);
int iSuspendThread(int id);
void iSyncDCache(int start, int end);
int iWakeupThread(int id);
void scePrintf(char *fmt, ...);
#endif
