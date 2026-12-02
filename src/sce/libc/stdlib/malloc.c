#include <stdlib.h>
#include <reent.h>
#include <libc_internal.h>

void *malloc(size_t nbytes) {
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
