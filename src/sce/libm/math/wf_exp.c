/* libm.a member wf_exp.o (STA: this game's libm is built with _IEEE_LIBM: the
 * wrapper only calls the kernel) */
#include <math.h>
#include <math_private.h>

float expf(float x) {
    return __ieee754_expf(x);
}
