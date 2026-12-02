#ifndef STRING_H
#define STRING_H

#include "sdk/stddef.h"

void *memchr(const void *s, int c, size_t n);
int memcmp(const void *s1, const void *s2, size_t n);
void *memcpy(void *dst, const void *src, size_t n);
void *memmove(void *dst, const void *src, size_t n);
void *memset(void *dst, int c, size_t n);

#ifdef __MWERKS__
/* CodeWarrior expands the standard spelling of these inline; the game calls
   the library */
char *strcat(void *dst, const void *src);
int strcmp(const void *s1, const void *s2);
char *strcpy(void *dst, const void *src);
unsigned int strlen(const void *s);
#else
char *strcat(char *dst, const char *src);
int strcmp(const char *s1, const char *s2);
char *strcpy(char *dst, const char *src);
size_t strlen(const char *s);
#endif

char *strchr(const char *s, int c);
int strncmp(const char *s1, const char *s2, size_t n);
char *strncpy(char *dst, const char *src, size_t n);
void bzero(void *b, size_t length);
char *index(const char *s, int c);
#endif
