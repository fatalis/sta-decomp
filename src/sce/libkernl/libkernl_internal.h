#ifndef LIBKERNL_INTERNAL_H
#define LIBKERNL_INTERNAL_H

#include <deci2.h>
#include <eekernel.h>
#include <sifcmd.h>
#include <sifdev.h>
#include <sifrpc.h>

extern char __ps2_klibinfo__[];
extern char _kDebugException[];
extern int _kEntry3;
extern char _kTLBTrap[];

int Deci2Call(int req, void *args);
void InitAlarm(void);
void InitOsd(void);
int InitTLB(void);
int InitTLB32MB(void);
void InitTLBFunctions(void);
int InitThread(void);
void _ExecOSD(int argc, char **argv);
int _ExecPS2(void *entry, void *gp, int argc, char **argv);
void _Exit(int status);
void _InitSys(void);
void _LoadExecPS2(const char *name, int argc, char **argv);
void _change_addr(void *pkt, void *data);
int _iSuspendThread(void);
int _iWakeupThread(void);
void _kExitTLBHandler(void);
void _kTLBException(void);
void _request_bind(void *pkt, void *data);
void _request_call(void *pkt, void *data);
void _request_end(void *pkt, void *data);
void _request_rdata(void *pkt, void *data);
int _sceCallCode(void *name, int code);
void _sceFsIobSemaMK(void);
void _sceFsSigSema(void);
void _sceIDC(int start, int end);
void _sceSDC(int start, int end);
int _sceSifCmdIntrHdlr(int channel);
int _sceSifLoadElfPart(void *name, int sec, int out, int rpcno);
int _sceSifLoadModule(void *name, int arglen, int args, int ret, int rpcno);
int _sceSifLoadModuleBuffer(void *addr, int arglen, int args, void *ret);
int _sceSifSendCmd(int cid, int mode, void *pkt, int pktsize, void *src, void *dest, int size);
void _set_sreg(void *pkt, void *data);
void deci2Putchar(int c);
void *get_iob(unsigned int i);
void kExpandScratchPad(void);
void kGetTLBEntry(void);
void kProbeTLBEntry(void);
void kPutTLBEntry(void);
void kSetTLBEntry(void);
void kprintf(char *fmt, ...);
void kputs(char *s);
void sceResetttyinit(void);
void sceTtyHandler(int event, int param, void *opt);
int sceTtyInit(void);
int sceTtyRead(void *buf, int size);
int sceTtyWrite(const char *buf, int len);
void topThread(void *arg);
#endif
