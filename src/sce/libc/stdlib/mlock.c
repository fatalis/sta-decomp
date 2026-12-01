/* libc.a member mlock.o.  STA: this game's libc locks malloc per thread
 * (kfiv-decomp's newlib stub does nothing): a recursive lock on the
 * semaphore libkernl's _InitSys creates (initsys.c's __malloc_sema). */
#include <eekernel.h>
#include <reent.h>
#include <libc_internal.h>

static int lock_owner = -1; /* derived name */
static int lock_count = 0; /* derived name */

void __malloc_lock(struct _reent *ptr) {
    int id = GetThreadId();

    if (lock_owner == id) {
        lock_count++;
        return;
    }
    WaitSema(__malloc_sema);
    lock_owner = id;
    lock_count++;
}

void __malloc_unlock(struct _reent *ptr) {
    if (--lock_count == 0) {
        lock_owner = -1;
        SignalSema(__malloc_sema);
    }
}
