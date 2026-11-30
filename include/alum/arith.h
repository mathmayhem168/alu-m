/*
 * alu-m — integer arithmetic.
 *
 * Every function returns an alu_result_t with flags filled in.
 * Operations come in unsigned/signed pairs where the result differs
 * (multiply, divide); add/sub set both CARRY (unsigned) and OVERFLOW
 * (signed) like real hardware, so one function serves both.
 */
#ifndef ALUM_ARITH_H
#define ALUM_ARITH_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Addition / subtraction ---------------------------------------------- */

alu_result_t alu_add(alu_word_t a, alu_word_t b);
alu_result_t alu_adc(alu_word_t a, alu_word_t b, bool carry_in);   /* add with carry     */
alu_result_t alu_sub(alu_word_t a, alu_word_t b);
alu_result_t alu_sbb(alu_word_t a, alu_word_t b, bool borrow_in);  /* sub with borrow    */

alu_result_t alu_inc(alu_word_t a);
alu_result_t alu_dec(alu_word_t a);
alu_result_t alu_neg(alu_word_t a);                                /* two's complement   */

/* Computes a - b for flags only; result.value is left as 0. */
alu_result_t alu_cmp(alu_word_t a, alu_word_t b);

/* ---- Multiplication ------------------------------------------------------ */

/* Full 128-bit product: value = low 64 bits, hi = high 64 bits.
 * CARRY and OVERFLOW are set when hi is significant. */
alu_result_t alu_mul(alu_word_t a, alu_word_t b);    /* unsigned */
alu_result_t alu_imul(alu_word_t a, alu_word_t b);   /* signed   */

/* ---- Division ------------------------------------------------------------ */

/* value = quotient, hi = remainder.
 * status = ALU_ERR_DIV_BY_ZERO when b == 0.
 * alu_idiv sets OVERFLOW for INT64_MIN / -1. */
alu_result_t alu_div(alu_word_t a, alu_word_t b);    /* unsigned */
alu_result_t alu_idiv(alu_word_t a, alu_word_t b);   /* signed, truncates toward zero */

#ifdef __cplusplus
}
#endif

#endif /* ALUM_ARITH_H */
