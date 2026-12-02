#ifndef EE_BUILTINS_H
#define EE_BUILTINS_H

/* ee-gcc 2.9x builtins that the EE varargs code uses directly: the address
   after a named argument in the register save area, and how many argument
   registers the named arguments took. Modern compilers no longer have them;
   these stand-ins let such a compiler parse the code and are never used by
   the retail compilers (CodeWarrior, ee-gcc). The arithmetic around them is
   EE eabi specific. */
#if !defined(__MWERKS__) && !defined(__R5900)
#define __builtin_next_arg(arg) ((char *)&(arg) + sizeof(arg))
#define __builtin_args_info(n) 0
/* CodeWarrior intrinsic for the R5900 rsqrt.s instruction: a / sqrt(b) */
#define __rsqrt(a, b) ((a) / __builtin_sqrtf(b))
#endif

/* The varargs list as the EE code builds it: a plain char * for the retail compilers, the
   compiler's own va_list elsewhere. */
#if defined(__MWERKS__) || defined(__R5900)
typedef char *ee_va_list;
#else
typedef __builtin_va_list ee_va_list;
#endif
#endif
