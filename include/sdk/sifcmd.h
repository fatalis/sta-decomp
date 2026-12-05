#ifndef SIFCMD_H
#define SIFCMD_H

typedef struct {
    unsigned int psize : 8;
    unsigned int dsize : 24;
    void *dest;
    unsigned int cid;
    unsigned int opt;
} sceSifCmdHdr;

typedef struct {
    void (*func)();
    void *data;
} sceSifCmdData;

typedef struct {
    sceSifCmdHdr chdr;
    int newaddr;
} sceSifCmdCSData;

typedef struct {
    sceSifCmdHdr chdr;
    int rno;
    int value;
} sceSifCmdSRData;

typedef struct {
    sceSifCmdHdr chdr;
    int size;
    int mode;
    char arg[80];
} sceSifCmdResetData;

unsigned int isceSifSendCmd(int cid, void *pkt, int pktsize, void *src, void *dest, int size);
void sceSifAddCmdHandler(int cid, void (*func)(), void *data);
void sceSifExitCmd(void);
void *sceSifGetDataTable(void);
int sceSifGetSreg(int reg);
void sceSifInitCmd(void);
void sceSifRemoveCmdHandler(int cid);
unsigned int sceSifSendCmd(int cid, void *pkt, int pktsize, void *src, void *dest, int size);
sceSifCmdData *sceSifSetCmdBuffer(sceSifCmdData *db, int size);
int sceSifSetSreg(int reg, int val);
sceSifCmdData *sceSifSetSysCmdBuffer(sceSifCmdData *db, int size);
#endif
