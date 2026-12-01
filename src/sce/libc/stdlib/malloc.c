/* libc.a member malloc.o (STA: not in kfiv-decomp).  This libc's malloc and
 * free take the per-thread malloc lock (mlock.c) around the reentrant
 * calls. */
#include <stdlib.h>
#include <reent.h>
#include <libc_internal.h>

void *malloc(unsigned int nbytes) {
    void *p;

    __malloc_lock(_impure_ptr);
    p = _malloc_r(_impure_ptr, nbytes);
    __malloc_unlock(_impure_ptr);
    return p;
}

void free(void *aptr) {
    __malloc_lock(_impure_ptr);
    _free_r(_impure_ptr, aptr);
    __malloc_unlock(_impure_ptr);
}
