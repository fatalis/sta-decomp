#ifndef STDIO_H
#define STDIO_H

#include "sdk/ee_builtins.h"
#include "sdk/stddef.h"

typedef struct __sFILE FILE;

int fflush(FILE *fp);
int printf(const char *fmt, ...);
int sprintf(char *str, const char *fmt, ...);
int vfprintf(FILE *fp, const char *fmt, ee_va_list ap);
int vsnprintf(char *str, size_t size, const char *fmt, ee_va_list ap);
#endif
