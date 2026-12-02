#ifndef STDIO_H
#define STDIO_H

#include "sdk/stddef.h"

#include "sdk/ee_builtins.h"

typedef struct __sFILE FILE;

int printf(const char *fmt, ...);
int sprintf(char *str, const char *fmt, ...);
int vsnprintf(char *str, size_t size, const char *fmt, ee_va_list ap);
int vfprintf(FILE *fp, const char *fmt, ee_va_list ap);
int fflush(FILE *fp);
#endif
