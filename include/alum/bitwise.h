/*
 * alu-m — bitwise logic, shifts and rotates.
 *
 * Shift/rotate amounts are taken modulo ALU_WORD_BITS (like x86-64),
 * so shifting by 64 or more is well defined. CARRY receives the last
 * bit shifted out; it is cleared for a shift of 0.
 */
#ifndef ALUM_BITWISE_H
#define ALUM_BITWISE_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Logic gates --------------------------------------------------------- */

alu_result_t alu_and(alu_word_t a, alu_word_t b);
alu_result_t alu_or(alu_word_t a, alu_word_t b);
alu_result_t alu_xor(alu_word_t a, alu_word_t b);
alu_result_t alu_not(alu_word_t a);
alu_result_t alu_nand(alu_word_t a, alu_word_t b);
alu_result_t alu_nor(alu_word_t a, alu_word_t b);
alu_result_t alu_xnor(alu_word_t a, alu_word_t b);

/* ---- Shifts -------------------------------------------------------------- */

alu_result_t alu_shl(alu_word_t a, unsigned amount);   /* logical left           */
alu_result_t alu_shr(alu_word_t a, unsigned amount);   /* logical right          */
alu_result_t alu_sar(alu_word_t a, unsigned amount);   /* arithmetic right       */

/* ---- Rotates ------------------------------------------------------------- */

alu_result_t alu_rol(alu_word_t a, unsigned amount);
alu_result_t alu_ror(alu_word_t a, unsigned amount);

#ifdef __cplusplus
}
#endif

#endif /* ALUM_BITWISE_H */
