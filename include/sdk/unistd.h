#ifndef UNISTD_H
#define UNISTD_H

void _exit(int status);
int close(int fd);
int getpid(void);
int isatty(int fd);
long lseek(int fd, long offset, int whence);
int read(int fd, void *buf, int size);
void *sbrk(int incr);
int write(int fd, const void *buf, int size);
#endif
