#ifndef LIBSDR_H
#define LIBSDR_H

int sceSdRemote(int arg, ...);
int sceSdRemoteInit(void);
void (*sceSdRemoteSetEndFunc(void (*func)(void *)))(void *);
int sceSdTransToIOP(void *buff, unsigned int sendAddr, unsigned int size, unsigned int isBlock);
#endif
