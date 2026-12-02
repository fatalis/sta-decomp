#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <reent.h>

#ifdef __R5900
int _sprintf_r(void *ptr, int str, int fmt, ...) {
    char buf[0x60];
    char *va = (char *)__builtin_next_arg(fmt) - 40;
    int n;

    *(int *)(buf + 0x0) = str;
    *(int *)(buf + 0x8) = 0x7FFFFFFF;
    *(short *)(buf + 0xC) = 0x208;
    *(int *)(buf + 0x10) = str;
    *(int *)(buf + 0x14) = 0x7FFFFFFF;
    *(int *)(buf + 0x54) = (int)ptr;
    n = vfprintf((FILE *)buf, (const char *)fmt, va);
    *(char *)(*(int *)(buf + 0x0)) = 0;

    return n;
}

int sprintf(char *str, const char *fmt, ...) {
    char buf[0x60];
    char *va = (char *)__builtin_next_arg(fmt) - 48;
    int n;

    *(int *)(buf + 0x0) = (int)str;
    *(int *)(buf + 0x8) = 0x7FFFFFFF;
    *(short *)(buf + 0xC) = 0x208;
    *(int *)(buf + 0x10) = (int)str;
    *(int *)(buf + 0x14) = 0x7FFFFFFF;
    *(int *)(buf + 0x54) = (int)_impure_ptr;
    n = vfprintf((FILE *)buf, (const char *)fmt, va);
    *(char *)(*(int *)(buf + 0x0)) = 0;

    return n;
}
#else
/* The EE eabi code above builds a FILE by offset and walks the register save area; elsewhere,
   the same string FILE with plain varargs. */
static int sprintf_to(struct _reent *ptr, char *str, const char *fmt, ee_va_list ap) {
    FILE f;
    int n;

    f.flags = 0x208; /* __SWR | __SSTR */
    f.bf.base = f.p = (unsigned char *)str;
    f.bf.size = f.w = 0x7FFFFFFF;
    f.data = ptr;
    n = vfprintf(&f, fmt, ap);
    *f.p = 0;

    return n;
}

int _sprintf_r(struct _reent *ptr, char *str, const char *fmt, ...) {
    ee_va_list ap;
    int n;

    __builtin_va_start(ap, fmt);
    n = sprintf_to(ptr, str, fmt, ap);
    __builtin_va_end(ap);

    return n;
}

int sprintf(char *str, const char *fmt, ...) {
    ee_va_list ap;
    int n;

    __builtin_va_start(ap, fmt);
    n = sprintf_to(_impure_ptr, str, fmt, ap);
    __builtin_va_end(ap);

    return n;
}
#endif
