/*
 * alu-m — core types shared by every module.
 */
#ifndef ALUM_TYPES_H
#define ALUM_TYPES_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Machine word -------------------------------------------------------- */

typedef uint64_t alu_word_t;   /* raw 64-bit register value            */
typedef int64_t  alu_sword_t;  /* same bits, interpreted as signed     */

#define ALU_WORD_BITS  64u
#define ALU_WORD_MAX   UINT64_MAX
#define ALU_SWORD_MAX  INT64_MAX
#define ALU_SWORD_MIN  INT64_MIN

/* ---- Status register ----------------------------------------------------- */

/* Bitmask of ALU_FLAG_* values (see flags.h). */
typedef uint8_t alu_flags_t;

/* ---- Operation status ---------------------------------------------------- */

typedef enum alu_status {
    ALU_OK = 0,
    ALU_ERR_DIV_BY_ZERO,     /* divisor was zero                          */
    ALU_ERR_INVALID_OPCODE,  /* alu_execute() received an unknown opcode  */
    ALU_ERR_DOMAIN           /* input outside the operation's domain      */
} alu_status_t;

/* ---- Result of every ALU operation --------------------------------------- */

typedef struct alu_result {
    alu_word_t   value;   /* primary result (low word / quotient)         */
    alu_word_t   hi;      /* secondary result (high word of a multiply,
                             remainder of a divide); 0 when unused        */
    alu_flags_t  flags;   /* status flags produced by the operation       */
    alu_status_t status;  /* ALU_OK unless the operation faulted          */
} alu_result_t;

#ifdef __cplusplus
}
#endif

#endif /* ALUM_TYPES_H */
