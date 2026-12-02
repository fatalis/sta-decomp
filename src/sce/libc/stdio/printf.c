#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <reent.h>
#include <libc_internal.h>

#ifdef __R5900
int _printf_r(struct _reent *ptr, const char *fmt, ...) {
    char *ap = (char *)__builtin_next_arg(fmt) - 0x30;

    return _vfprintf_r(ptr, ptr->out, fmt, ap);
}

int printf(const char *fmt, ...) {
    void *args = (char *)__builtin_next_arg(fmt) - 0x38;
    int s = (int)_impure_ptr;

    *(int *)(*(int *)(s + 8) + 0x54) = s;

    return vfprintf((FILE *)*(int *)(s + 8), fmt, args);
}
#else
/* The EE eabi code above walks the register save area; elsewhere, plain varargs. */
int _printf_r(struct _reent *ptr, const char *fmt, ...) {
    ee_va_list ap;
    int n;

    __builtin_va_start(ap, fmt);
    n = _vfprintf_r(ptr, ptr->out, fmt, ap);
    __builtin_va_end(ap);

    return n;
}

int printf(const char *fmt, ...) {
    ee_va_list ap;
    int n;

    __builtin_va_start(ap, fmt);
    _impure_ptr->out->data = _impure_ptr;
    n = vfprintf(_impure_ptr->out, fmt, ap);
    __builtin_va_end(ap);

    return n;
}
#endif
