#ifndef DECI2_H
#define DECI2_H

void sceDeci2Close(int s);
void sceDeci2ExLock(int s);
int sceDeci2ExRecv(int s, void *buf, unsigned short len);
void sceDeci2ExReqSend(int s, signed char dest);
int sceDeci2ExSend(int s, void *buf, unsigned short len);
void sceDeci2ExUnLock(int s);
int sceDeci2Open(unsigned short protocol, void *opt, void *handler);
void sceDeci2Poll(int s);
int sceDeci2ReqSend(int s, signed char dest);
#endif
