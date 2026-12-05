#ifndef STDLIB_H
#define STDLIB_H

#include "sdk/stddef.h"

#define MB_CUR_MAX __mb_cur_max

struct _reent;

typedef struct {
    int quot;
    int rem;
} div_t;

extern int __mb_cur_max;

void *_calloc_r(struct _reent *reent_ptr, unsigned int n, unsigned int elem_size);
void _free_r(struct _reent *reent_ptr, void *mem);
void *_malloc_r(struct _reent *reent_ptr, int bytes);
int _mbtowc_r(struct _reent *r, int *pwc, const char *s, int n, int *state);
void *_memalign_r(struct _reent *reent_ptr, unsigned int alignment, unsigned int bytes);
long _strtol_r(struct _reent *rptr, const char *nptr, char **endptr, int base);
int abs(int i);
/* abs by address: CodeWarrior inlines a call spelled abs, the game calls the function */
int abs_call(int i);
int atoi(const char *str);
div_t div(int numer, int denom);
void exit(int code);
void free(void *aptr);
void *malloc(size_t nbytes);
void *memalign(size_t align, size_t nbytes);
int rand(void);
void srand(unsigned int seed);
long strtol(const char *s, char **ptr, int base);
#endif
