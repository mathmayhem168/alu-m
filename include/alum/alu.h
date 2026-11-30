/*
 * alu-m — opcode dispatcher (the "control unit").
 *
 * alu_execute() is the hardware-style entry point: give it an opcode,
 * two operands and the incoming status register, get a result back.
 * Unary ops ignore b; shifts/rotates use the low bits of b as the amount;
 * ADC/SBB read ALU_FLAG_CARRY from flags_in.
 */
#ifndef ALUM_ALU_H
#define ALUM_ALU_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum alu_opcode {
    /* arithmetic */
    ALU_OP_ADD,
    ALU_OP_ADC,
    ALU_OP_SUB,
    ALU_OP_SBB,
    ALU_OP_INC,
    ALU_OP_DEC,
    ALU_OP_NEG,
    ALU_OP_CMP,
    ALU_OP_MUL,
    ALU_OP_IMUL,
    ALU_OP_DIV,
    ALU_OP_IDIV,

    /* bitwise */
    ALU_OP_AND,
    ALU_OP_OR,
    ALU_OP_XOR,
    ALU_OP_NOT,
    ALU_OP_NAND,
    ALU_OP_NOR,
    ALU_OP_XNOR,
    ALU_OP_SHL,
    ALU_OP_SHR,
    ALU_OP_SAR,
    ALU_OP_ROL,
    ALU_OP_ROR,

    /* advanced math */
    ALU_OP_POW,
    ALU_OP_ISQRT,
    ALU_OP_GCD,
    ALU_OP_LCM,
    ALU_OP_ABS,
    ALU_OP_MIN,
    ALU_OP_MAX,
    ALU_OP_IMIN,
    ALU_OP_IMAX,
    ALU_OP_POPCOUNT,
    ALU_OP_CLZ,
    ALU_OP_CTZ,

    ALU_OP_COUNT  /* number of opcodes; not a valid opcode */
} alu_opcode_t;

/* Executes one operation. Returns status ALU_ERR_INVALID_OPCODE for
 * op >= ALU_OP_COUNT. */
alu_result_t alu_execute(alu_opcode_t op, alu_word_t a, alu_word_t b, alu_flags_t flags_in);

/* Mnemonic such as "ADD"; "???" for an invalid opcode. */
const char *alu_opcode_name(alu_opcode_t op);

/* Number of operands the opcode uses (1 or 2); 0 for an invalid opcode. */
unsigned alu_opcode_arity(alu_opcode_t op);

/* Human-readable text for a status code. */
const char *alu_status_str(alu_status_t status);

#ifdef __cplusplus
}
#endif

#endif /* ALUM_ALU_H */
