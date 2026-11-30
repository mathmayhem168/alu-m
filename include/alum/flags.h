/*
 * alu-m — status flags (the ALU's "status register").
 */
#ifndef ALUM_FLAGS_H
#define ALUM_FLAGS_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Flag bits ----------------------------------------------------------- */

#define ALU_FLAG_ZERO      ((alu_flags_t)(1u << 0)) /* Z: result == 0                      */
#define ALU_FLAG_CARRY     ((alu_flags_t)(1u << 1)) /* C: unsigned carry out / borrow      */
#define ALU_FLAG_OVERFLOW  ((alu_flags_t)(1u << 2)) /* V: signed overflow                  */
#define ALU_FLAG_NEGATIVE  ((alu_flags_t)(1u << 3)) /* N: bit 63 of result is set          */
#define ALU_FLAG_PARITY    ((alu_flags_t)(1u << 4)) /* P: low byte has even number of 1s   */

#define ALU_FLAG_NONE      ((alu_flags_t)0u)

/* ---- Inline helpers ------------------------------------------------------ */

static inline bool alu_flag_is_set(alu_flags_t flags, alu_flags_t flag)
{
    return (flags & flag) != 0;
}

static inline alu_flags_t alu_flag_set(alu_flags_t flags, alu_flags_t flag, bool on)
{
    return on ? (alu_flags_t)(flags | flag) : (alu_flags_t)(flags & (alu_flags_t)~flag);
}

/* ---- Flag computation (flags.c) ------------------------------------------ */

/* Z, N and P derived purely from a result value. */
alu_flags_t alu_flags_from_value(alu_word_t value);

/* Full flag set for a + b (+ carry_in) = result. */
alu_flags_t alu_flags_add(alu_word_t a, alu_word_t b, alu_word_t result, bool carry_out);

/* Full flag set for a - b (- borrow_in) = result. */
alu_flags_t alu_flags_sub(alu_word_t a, alu_word_t b, alu_word_t result, bool borrow_out);

/* Writes a human-readable form such as "Z-C-V-N-P" into buf (>= 6 bytes). */
void alu_flags_to_string(alu_flags_t flags, char *buf, unsigned buf_len);

#ifdef __cplusplus
}
#endif

#endif /* ALUM_FLAGS_H */
