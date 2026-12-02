#include "fp-bit.h"

float __make_fp(int class, int sign, int exp, int frac) {
    fp_number_type buf;

    buf.class = class;
    buf.sign = sign;
    buf.normal_exp = exp;
    buf.fraction = frac;

    return __pack_f(&buf);
}
