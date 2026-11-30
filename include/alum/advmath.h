/*
 * alu-m — advanced integer math built on top of the core ALU.
 */
#ifndef ALUM_ADVMATH_H
#define ALUM_ADVMATH_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Powers and roots ---------------------------------------------------- */

/* base^exp (unsigned). CARRY/OVERFLOW set if the result wrapped. */
alu_result_t alu_pow(alu_word_t base, alu_word_t exp);

/* floor(sqrt(a)). */
alu_result_t alu_isqrt(alu_word_t a);

/* ---- Number theory ------------------------------------------------------- */

alu_result_t alu_gcd(alu_word_t a, alu_word_t b);
/* OVERFLOW set if the LCM does not fit in 64 bits. */
alu_result_t alu_lcm(alu_word_t a, alu_word_t b);

/* ---- Signed helpers ------------------------------------------------------ */

/* |a| as signed. OVERFLOW set for INT64_MIN. */
alu_result_t alu_abs(alu_word_t a);
alu_result_t alu_min(alu_word_t a, alu_word_t b);    /* unsigned */
alu_result_t alu_max(alu_word_t a, alu_word_t b);    /* unsigned */
alu_result_t alu_imin(alu_word_t a, alu_word_t b);   /* signed   */
alu_result_t alu_imax(alu_word_t a, alu_word_t b);   /* signed   */

/* ---- Bit counting -------------------------------------------------------- */

alu_result_t alu_popcount(alu_word_t a);   /* number of set bits                 */
alu_result_t alu_clz(alu_word_t a);        /* leading zeros; 64 when a == 0      */
alu_result_t alu_ctz(alu_word_t a);        /* trailing zeros; 64 when a == 0     */

#ifdef __cplusplus
}
#endif

#endif /* ALUM_ADVMATH_H */
