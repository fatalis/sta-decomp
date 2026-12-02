#ifndef STDDEF_H
#define STDDEF_H

#ifndef _SIZE_T_DEFINED
#define _SIZE_T_DEFINED
#if defined(__MWERKS__) || defined(__R5900)
typedef unsigned int size_t;
#else
typedef __SIZE_TYPE__ size_t;
#endif
#endif

#endif
