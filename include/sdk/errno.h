#ifndef ERRNO_H
#define ERRNO_H

#define ERANGE 34

extern int errno;

int *__errno(void);
#endif
