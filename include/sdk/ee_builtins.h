#ifndef EE_BUILTINS_H
#define EE_BUILTINS_H

/* ee-gcc 2.9x builtins that the EE varargs code uses directly: the address
   after a named argument in the register save area, and how many argument
   registers the named arguments took. Modern compilers no longer have them;
   these stand-ins let such a compiler parse the code and are never used by
   the retail compilers. The arithmetic around them is EE eabi specific. */
#if defined(__clang__) || (defined(__GNUC__) && __GNUC__ >= 3)
#define __builtin_next_arg(arg) ((char *)&(arg) + sizeof(arg))
#define __builtin_args_info(n) 0
/* CodeWarrior intrinsic for the R5900 rsqrt.s instruction: a / sqrt(b) */
#define __rsqrt(a, b) ((a) / __builtin_sqrtf(b))
#endif
#endif
