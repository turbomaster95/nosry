#ifndef DISASM_H
#define DISASM_H

#include "vm.h"

// Function decls
void VM_disassemble_inst(const Inst *inst, u32 pc, char *buf, size_t buf_size);
void VM_disassemble_stream(const Inst *program, size_t count, FILESTRUCT *out);

#ifdef DISASM_IMPLEMENTATION

#ifdef NOSRY_64BIT
    #define DISASM_SWORD_FMT "%" PRId64
    #define DISASM_SWORD_PLUS_FMT "%+" PRId64
    #define DISASM_ADDR_FMT "0x%016" PRIX64
    #define DISASM_SWORD_ARG(v) ((int64_t)(v))
    #define DISASM_ADDR_ARG(v) ((uint64_t)(v))
#else
    #define DISASM_SWORD_FMT "%" PRId32
    #define DISASM_SWORD_PLUS_FMT "%+" PRId32
    #define DISASM_ADDR_FMT "0x%08" PRIX32
    #define DISASM_SWORD_ARG(v) ((int32_t)(v))
    #define DISASM_ADDR_ARG(v) ((uint32_t)(v))
#endif

void VM_disassemble_inst(const Inst *inst, u32 pc, char *buf, size_t buf_size) {
    if (!inst || !buf || buf_size == 0) return;

    uint64_t offset = inst->imm < 0 ? (uint64_t)(-(int64_t)(inst->imm + 1)) + 1 : (uint64_t)inst->imm;
    int64_t target = (int64_t)pc + 1 + (int64_t)inst->imm;

    switch (inst->opcode) {
        case OP_NOP:
            snprintf(buf, buf_size, "NOP");
            break;
        case OP_MOV:
            snprintf(buf, buf_size, "MOV      R%u, " DISASM_SWORD_FMT, inst->dest, DISASM_SWORD_ARG(inst->imm));
            break;
        case OP_MOVR:
            snprintf(buf, buf_size, "MOVR     R%u, R%u", inst->dest, inst->src);
            break;
        case OP_MOVPC:
            snprintf(buf, buf_size, "MOVPC    R%u", inst->dest);
            break;
        case OP_ADD:
            snprintf(buf, buf_size, "ADD      R%u, R%u", inst->dest, inst->src);
            break;
        case OP_ADDI:
            snprintf(buf, buf_size, "ADDI     R%u, " DISASM_SWORD_FMT, inst->dest, DISASM_SWORD_ARG(inst->imm));
            break;
        case OP_SUB:
            snprintf(buf, buf_size, "SUB      R%u, R%u", inst->dest, inst->src);
            break;
        case OP_SUBI:
            snprintf(buf, buf_size, "SUBI     R%u, " DISASM_SWORD_FMT, inst->dest, DISASM_SWORD_ARG(inst->imm));
            break;
        case OP_MUL:
            snprintf(buf, buf_size, "MUL      R%u, R%u", inst->dest, inst->src);
            break;
        case OP_MULI:
            snprintf(buf, buf_size, "MULI     R%u, " DISASM_SWORD_FMT, inst->dest, DISASM_SWORD_ARG(inst->imm));
            break;
        case OP_DIV:
            snprintf(buf, buf_size, "DIV      R%u, R%u", inst->dest, inst->src);
            break;
        case OP_DIVI:
            snprintf(buf, buf_size, "DIVI     R%u, " DISASM_SWORD_FMT, inst->dest, DISASM_SWORD_ARG(inst->imm));
            break;
        case OP_MOD:
            snprintf(buf, buf_size, "MOD      R%u, R%u", inst->dest, inst->src);
            break;
        case OP_AND:
            snprintf(buf, buf_size, "AND      R%u, R%u", inst->dest, inst->src);
            break;
        case OP_OR:
            snprintf(buf, buf_size, "OR       R%u, R%u", inst->dest, inst->src);
            break;
        case OP_XOR:
            snprintf(buf, buf_size, "XOR      R%u, R%u", inst->dest, inst->src);
            break;
        case OP_NOT:
            snprintf(buf, buf_size, "NOT      R%u", inst->dest);
            break;
        case OP_SHR:
            snprintf(buf, buf_size, "SHR      R%u, " DISASM_SWORD_FMT, inst->dest, DISASM_SWORD_ARG(inst->imm));
            break;
        case OP_SHL:
            snprintf(buf, buf_size, "SHL      R%u, " DISASM_SWORD_FMT, inst->dest, DISASM_SWORD_ARG(inst->imm));
            break;
        case OP_SHRR:
            snprintf(buf, buf_size, "SHRR     R%u, R%u", inst->dest, inst->src);
            break;
        case OP_SHLR:
            snprintf(buf, buf_size, "SHLR     R%u, R%u", inst->dest, inst->src);
            break;
        case OP_CMP:
            snprintf(buf, buf_size, "CMP      R%u, R%u", inst->dest, inst->src);
            break;
        case OP_CMPI:
            snprintf(buf, buf_size, "CMPI     R%u, " DISASM_SWORD_FMT, inst->dest, DISASM_SWORD_ARG(inst->imm));
            break;
        case OP_JMP:
            snprintf(buf, buf_size, "JMP      " DISASM_ADDR_FMT, DISASM_ADDR_ARG(inst->imm));
            break;
        case OP_JMPO:
            snprintf(buf, buf_size, "JMPO     " DISASM_SWORD_PLUS_FMT " (-> " DISASM_ADDR_FMT ")", DISASM_SWORD_ARG(inst->imm), DISASM_ADDR_ARG(target));
            break;
        case OP_JZ:
            snprintf(buf, buf_size, "JZ       " DISASM_ADDR_FMT, DISASM_ADDR_ARG(inst->imm));
            break;
        case OP_JNZ:
            snprintf(buf, buf_size, "JNZ      " DISASM_ADDR_FMT, DISASM_ADDR_ARG(inst->imm));
            break;
        case OP_JLT:
            snprintf(buf, buf_size, "JLT      " DISASM_ADDR_FMT, DISASM_ADDR_ARG(inst->imm));
            break;
        case OP_JGT:
            snprintf(buf, buf_size, "JGT      " DISASM_ADDR_FMT, DISASM_ADDR_ARG(inst->imm));
            break;
        case OP_JZO:
            snprintf(buf, buf_size, "JZO      " DISASM_SWORD_PLUS_FMT " (-> " DISASM_ADDR_FMT ")", DISASM_SWORD_ARG(inst->imm), DISASM_ADDR_ARG(target));
            break;
        case OP_JNZO:
            snprintf(buf, buf_size, "JNZO     " DISASM_SWORD_PLUS_FMT " (-> " DISASM_ADDR_FMT ")", DISASM_SWORD_ARG(inst->imm), DISASM_ADDR_ARG(target));
            break;
        case OP_JLTO:
            snprintf(buf, buf_size, "JLTO     " DISASM_SWORD_PLUS_FMT " (-> " DISASM_ADDR_FMT ")", DISASM_SWORD_ARG(inst->imm), DISASM_ADDR_ARG(target));
            break;
        case OP_JGTO:
            snprintf(buf, buf_size, "JGTO     " DISASM_SWORD_PLUS_FMT " (-> " DISASM_ADDR_FMT ")", DISASM_SWORD_ARG(inst->imm), DISASM_ADDR_ARG(target));
            break;
        case OP_PUSH:
            snprintf(buf, buf_size, "PUSH     R%u", inst->src);
            break;
        case OP_PUSHI:
            snprintf(buf, buf_size, "PUSHI    " DISASM_SWORD_FMT, DISASM_SWORD_ARG(inst->imm));
            break;
        case OP_POP:
            snprintf(buf, buf_size, "POP      R%u", inst->dest);
            break;
        case OP_CALL:
            snprintf(buf, buf_size, "CALL     " DISASM_ADDR_FMT, DISASM_ADDR_ARG(inst->imm));
            break;
        case OP_CALLR:
            snprintf(buf, buf_size, "CALLR    " DISASM_SWORD_PLUS_FMT, DISASM_SWORD_ARG(inst->imm));
            break;
        case OP_RET:
            snprintf(buf, buf_size, "RET");
            break;
        case OP_LOAD:
            snprintf(buf, buf_size, "LOAD     R%u, [R%u %s %" PRIu64 "]", inst->dest, inst->src, inst->imm < 0 ? "-" : "+", offset);
            break;
        case OP_LOAD_PC:
            snprintf(buf, buf_size, "LOAD_PC  R%u, [PC + " DISASM_SWORD_FMT "]", inst->dest, DISASM_SWORD_ARG(inst->imm));
            break;
        case OP_STORE:
            snprintf(buf, buf_size, "STORE    [R%u %s %" PRIu64 "], R%u", inst->dest, inst->imm < 0 ? "-" : "+", offset, inst->src);
            break;
        case OP_LOADB:
            snprintf(buf, buf_size, "LOADB    R%u, [R%u %s %" PRIu64 "]", inst->dest, inst->src, inst->imm < 0 ? "-" : "+", offset);
            break;
        case OP_LOADB_PC:
            snprintf(buf, buf_size, "LOADB_PC R%u, [PC + " DISASM_SWORD_FMT "]", inst->dest, DISASM_SWORD_ARG(inst->imm));
            break;
        case OP_STOREB:
            snprintf(buf, buf_size, "STOREB   [R%u %s %" PRIu64 "], R%u", inst->dest, inst->imm < 0 ? "-" : "+", offset, inst->src);
            break;
        case OP_SYS:
            snprintf(buf, buf_size, "SYS      0x%08" PRIX32, (uint32_t)inst->imm);
            break;
        case OP_GETFP:
            snprintf(buf, buf_size, "GETFP    R%u", inst->dest);
            break;
        case OP_SETFP:
            snprintf(buf, buf_size, "SETFP    R%u", inst->src);
            break;
        case OP_LDF:
            snprintf(buf, buf_size, "LDF      R%u, [FP %s %" PRIu64 "]", inst->dest, inst->imm < 0 ? "-" : "+", offset);
            break;
        case OP_STF:
            snprintf(buf, buf_size, "STF      [FP %s %" PRIu64 "], R%u", inst->imm < 0 ? "-" : "+", offset, inst->src);
            break;
        case OP_LDFB:
            snprintf(buf, buf_size, "LDFB     R%u, [FP %s %" PRIu64 "]", inst->dest, inst->imm < 0 ? "-" : "+", offset);
            break;
        case OP_STFB:
            snprintf(buf, buf_size, "STFB     [FP %s %" PRIu64 "], R%u", inst->imm < 0 ? "-" : "+", offset, inst->src);
            break;
        case OP_CALL_REG:
            snprintf(buf, buf_size, "CALL_REG R%u", inst->src);
            break;
        case OP_JMP_REG:
            snprintf(buf, buf_size, "JMP_REG  R%u", inst->src);
            break;
        case OP_PUSHM:
            snprintf(buf, buf_size, "PUSHM    0x%" PRIX32, (uint32_t)inst->imm);
            break;
        case OP_POPM:
            snprintf(buf, buf_size, "POPM     0x%" PRIX32, (uint32_t)inst->imm);
            break;
        case OP_SAR:
            snprintf(buf, buf_size, "SAR      R%u, " DISASM_SWORD_FMT, inst->dest, DISASM_SWORD_ARG(inst->imm));
            break;
        case OP_SDIV:
            snprintf(buf, buf_size, "SDIV     R%u, R%u", inst->dest, inst->src);
            break;
        case OP_SMOD:
            snprintf(buf, buf_size, "SMOD     R%u, R%u", inst->dest, inst->src);
            break;
#ifndef NOSRY_NO_FLOAT
        case OP_FADD:
            snprintf(buf, buf_size, "FADD     R%u, R%u", inst->dest, inst->src);
            break;
        case OP_FSUB:
            snprintf(buf, buf_size, "FSUB     R%u, R%u", inst->dest, inst->src);
            break;
        case OP_FMUL:
            snprintf(buf, buf_size, "FMUL     R%u, R%u", inst->dest, inst->src);
            break;
        case OP_FDIV:
            snprintf(buf, buf_size, "FDIV     R%u, R%u", inst->dest, inst->src);
            break;
        case OP_FCMP:
            snprintf(buf, buf_size, "FCMP     R%u, R%u", inst->dest, inst->src);
            break;
        case OP_I2F:
            snprintf(buf, buf_size, "I2F      R%u, R%u", inst->dest, inst->src);
            break;
        case OP_F2I:
            snprintf(buf, buf_size, "F2I      R%u, R%u", inst->dest, inst->src);
            break;
#endif
        case OP_LEA:
            snprintf(buf, buf_size, "LEA      R%u, [R%u %s %" PRIu64 "]", inst->dest, inst->src, inst->imm < 0 ? "-" : "+", offset);
            break;
        case OP_MEMCPY:
            snprintf(buf, buf_size, "MEMCPY   R%u, R%u, " DISASM_SWORD_FMT, inst->dest, inst->src, DISASM_SWORD_ARG(inst->imm));
            break;
        case OP_MEMSET:
            snprintf(buf, buf_size, "MEMSET   R%u, R%u, " DISASM_SWORD_FMT, inst->dest, inst->src, DISASM_SWORD_ARG(inst->imm));
            break;
        case OP_THROW:
            snprintf(buf, buf_size, "THROW    R%u", inst->src);
            break;
        case OP_HALT:
            snprintf(buf, buf_size, "HALT");
            break;
        default:
            snprintf(buf, buf_size, "UNKNOWN  0x%02X", inst->opcode);
            break;
    }
}

void VM_disassemble_stream(const Inst *program, size_t count, FILESTRUCT *out) {
    if (!program) return;

    char inst_str[128];
    for (size_t i = 0; i < count; i++) {
        VM_disassemble_inst(&program[i], (u32)i, inst_str, sizeof(inst_str));

        const u8 *raw = (const u8 *)&program[i];
        PRINTF("%04zu:  ", i);
        for (size_t j = 0; j < sizeof(Inst); j++) PRINTF("%02X%s", raw[j], j + 1 == sizeof(Inst) ? "" : " ");
        PRINTF("  | %s\n", inst_str);
    }
}

#undef DISASM_SWORD_FMT
#undef DISASM_SWORD_PLUS_FMT
#undef DISASM_ADDR_FMT
#undef DISASM_SWORD_ARG
#undef DISASM_ADDR_ARG

#endif // DISASM_IMPLEMENTATION

#endif // DISASM_H
