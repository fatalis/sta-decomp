#include "dp-bit.h"

long long __make_dp(int class, int sign, int exp, long long frac) {
    fp_number_type_d s;

    s.class = class;
    s.sign = sign;
    s.normal_exp = exp;
    s.fraction.ll = frac;

    return __pack_d(&s);
}
