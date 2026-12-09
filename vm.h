#ifndef VM_H
#define VM_H

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <inttypes.h>
#include <limits.h>
#include <math.h>

#ifdef NOSRY_GLUE_GLOBAL
    #include <vmglue.h>
#else
    #include "glue.h"
#endif

#ifdef NOSRY_64BIT
    #define NOSRY_64
    typedef u64 vword;
    typedef i64 vsword;
    #define FMT_WORD_HEX "%016" PRIx64
    #define FMT_WORD_DEC "%" PRIu64
    #ifndef NOSRY_NO_FLOAT
        typedef double vfloat;
    #endif
#else
    #define NOSRY_32
    typedef u32 vword;
    typedef i32 vsword;
    #define FMT_WORD_HEX "%08" PRIx32
    #define FMT_WORD_DEC "%" PRIu32
    #ifndef NOSRY_NO_FLOAT
        typedef float vfloat;
    #endif
#endif

#define INST_NOP()                    ((Inst){ .opcode = OP_NOP })
#define INST_MOV(r_dst, immv)         ((Inst){ .opcode = OP_MOV, .dest = (r_dst), .imm = (immv) })
#define INST_MOVR(r_dst, r_src)       ((Inst){ .opcode = OP_MOVR, .dest = (r_dst), .src = (r_src) })
#define INST_MOVPC(r_dst)             ((Inst){ .opcode = OP_MOVPC, .dest = (r_dst) })
#define INST_ADD(r_dst, r_src)        ((Inst){ .opcode = OP_ADD, .dest = (r_dst), .src = (r_src) })
#define INST_ADDI(r_dst, immv)        ((Inst){ .opcode = OP_ADDI, .dest = (r_dst), .imm = (immv) })
#define INST_SUB(r_dst, r_src)        ((Inst){ .opcode = OP_SUB, .dest = (r_dst), .src = (r_src) })
#define INST_SUBI(r_dst, immv)        ((Inst){ .opcode = OP_SUBI, .dest = (r_dst), .imm = (immv) })
#define INST_MUL(r_dst, r_src)        ((Inst){ .opcode = OP_MUL, .dest = (r_dst), .src = (r_src) })
#define INST_MULI(r_dst, immv)        ((Inst){ .opcode = OP_MULI, .dest = (r_dst), .imm = (immv) })
#define INST_DIV(r_dst, r_src)        ((Inst){ .opcode = OP_DIV, .dest = (r_dst), .src = (r_src) })
#define INST_DIVI(r_dst, immv)        ((Inst){ .opcode = OP_DIVI, .dest = (r_dst), .imm = (immv) })
#define INST_MOD(r_dst, r_src)        ((Inst){ .opcode = OP_MOD, .dest = (r_dst), .src = (r_src) })
#define INST_AND(r_dst, r_src)        ((Inst){ .opcode = OP_AND, .dest = (r_dst), .src = (r_src) })
#define INST_OR(r_dst, r_src)         ((Inst){ .opcode = OP_OR, .dest = (r_dst), .src = (r_src) })
#define INST_XOR(r_dst, r_src)        ((Inst){ .opcode = OP_XOR, .dest = (r_dst), .src = (r_src) })
#define INST_NOT(r_dst)               ((Inst){ .opcode = OP_NOT, .dest = (r_dst) })
#define INST_SHR(r_dst, off)          ((Inst){ .opcode = OP_SHR, .dest = (r_dst), .imm = (off) })
#define INST_SHL(r_dst, off)          ((Inst){ .opcode = OP_SHL, .dest = (r_dst), .imm = (off) })
#define INST_SHRR(r_dst, r_src)       ((Inst){ .opcode = OP_SHRR, .dest = (r_dst), .src = (r_src) })
#define INST_SHLR(r_dst, r_src)       ((Inst){ .opcode = OP_SHLR, .dest = (r_dst), .src = (r_src) })
#define INST_CMP(r_dst, r_src)        ((Inst){ .opcode = OP_CMP, .dest = (r_dst), .src = (r_src) })
#define INST_CMPI(r_dst, immv)        ((Inst){ .opcode = OP_CMPI, .dest = (r_dst), .imm = (immv) })
#define INST_JMP(imm_addr)            ((Inst){ .opcode = OP_JMP, .imm = (imm_addr) })
#define INST_JMPO(off_addr)           ((Inst){ .opcode = OP_JMPO, .imm = (off_addr) })
#define INST_JZ(imm_addr)             ((Inst){ .opcode = OP_JZ, .imm = (imm_addr) })
#define INST_JNZ(imm_addr)            ((Inst){ .opcode = OP_JNZ, .imm = (imm_addr) })
#define INST_JLT(imm_addr)            ((Inst){ .opcode = OP_JLT, .imm = (imm_addr) })
#define INST_JGT(imm_addr)            ((Inst){ .opcode = OP_JGT, .imm = (imm_addr) })
#define INST_JZO(off_addr)            ((Inst){ .opcode = OP_JZO, .imm = (off_addr) })
#define INST_JNZO(off_addr)           ((Inst){ .opcode = OP_JNZO, .imm = (off_addr) })
#define INST_JLTO(off_addr)           ((Inst){ .opcode = OP_JLTO, .imm = (off_addr) })
#define INST_JGTO(off_addr)           ((Inst){ .opcode = OP_JGTO, .imm = (off_addr) })
#define INST_PUSH(r_src)              ((Inst){ .opcode = OP_PUSH, .src = (r_src) })
#define INST_PUSHI(immv)              ((Inst){ .opcode = OP_PUSHI, .imm = (immv) })
#define INST_POP(r_dst)               ((Inst){ .opcode = OP_POP, .dest = (r_dst) })
#define INST_CALL(imm_addr)           ((Inst){ .opcode = OP_CALL, .imm = (imm_addr) })
#define INST_CALLR(off_addr)          ((Inst){ .opcode = OP_CALLR, .imm = (off_addr) })
#define INST_RET()                    ((Inst){ .opcode = OP_RET })
#define INST_LOAD(r_dst, r_src, off)  ((Inst){ .opcode = OP_LOAD, .dest = (r_dst), .src = (r_src), .imm = (off) })
#define INST_LOAD_PC(r_dst, off)      ((Inst){ .opcode = OP_LOAD_PC, .dest = (r_dst), .imm = (off) })
#define INST_STORE(r_src, r_dst, off) ((Inst){ .opcode = OP_STORE, .src = (r_src), .dest = (r_dst), .imm = (off) })
#define INST_LOADB(r_dst, r_src, off) ((Inst){ .opcode = OP_LOADB, .dest = (r_dst), .src = (r_src), .imm = (off) })
#define INST_LOADB_PC(r_dst, off)     ((Inst){ .opcode = OP_LOADB_PC, .dest = (r_dst), .imm = (off) })
#define INST_STOREB(r_src, r_dst, off)((Inst){ .opcode = OP_STOREB, .src = (r_src), .dest = (r_dst), .imm = (off) })
#define INST_SYS(sys_code)            ((Inst){ .opcode = OP_SYS, .imm = (sys_code) })
#define INST_HALT()                   ((Inst){ .opcode = OP_HALT })

#define INST_GETFP(r_dst)              ((Inst){ .opcode = OP_GETFP, .dest = (r_dst) })
#define INST_SETFP(r_src)              ((Inst){ .opcode = OP_SETFP, .src = (r_src) })
#define INST_LDF(r_dst, off)           ((Inst){ .opcode = OP_LDF, .dest = (r_dst), .imm = (off) })
#define INST_STF(r_src, off)           ((Inst){ .opcode = OP_STF, .src = (r_src), .imm = (off) })
#define INST_LDFB(r_dst, off)          ((Inst){ .opcode = OP_LDFB, .dest = (r_dst), .imm = (off) })
#define INST_STFB(r_src, off)          ((Inst){ .opcode = OP_STFB, .src = (r_src), .imm = (off) })
#define INST_CALL_REG(r_src)           ((Inst){ .opcode = OP_CALL_REG, .src = (r_src) })
#define INST_JMP_REG(r_src)            ((Inst){ .opcode = OP_JMP_REG, .src = (r_src) })
#define INST_PUSHM(mask)               ((Inst){ .opcode = OP_PUSHM, .imm = (mask) })
#define INST_POPM(mask)                ((Inst){ .opcode = OP_POPM, .imm = (mask) })
#define INST_SAR(r_dst, off)           ((Inst){ .opcode = OP_SAR, .dest = (r_dst), .imm = (off) })
#define INST_SDIV(r_dst, r_src)        ((Inst){ .opcode = OP_SDIV, .dest = (r_dst), .src = (r_src) })
#define INST_SMOD(r_dst, r_src)        ((Inst){ .opcode = OP_SMOD, .dest = (r_dst), .src = (r_src) })
#define INST_LEA(r_dst, r_src, off)    ((Inst){ .opcode = OP_LEA, .dest = (r_dst), .src = (r_src), .imm = (off) })
#define INST_MEMCPY(r_dst, r_src, len) ((Inst){ .opcode = OP_MEMCPY, .dest = (r_dst), .src = (r_src), .imm = (len) })
#define INST_MEMSET(r_dst, r_src, len) ((Inst){ .opcode = OP_MEMSET, .dest = (r_dst), .src = (r_src), .imm = (len) })
#define INST_THROW(r_src)              ((Inst){ .opcode = OP_THROW, .src = (r_src) })

#ifndef NOSRY_NO_FLOAT
    #define INST_FADD(r_dst, r_src)    ((Inst){ .opcode = OP_FADD, .dest = (r_dst), .src = (r_src) })
    #define INST_FSUB(r_dst, r_src)    ((Inst){ .opcode = OP_FSUB, .dest = (r_dst), .src = (r_src) })
    #define INST_FMUL(r_dst, r_src)    ((Inst){ .opcode = OP_FMUL, .dest = (r_dst), .src = (r_src) })
    #define INST_FDIV(r_dst, r_src)    ((Inst){ .opcode = OP_FDIV, .dest = (r_dst), .src = (r_src) })
    #define INST_FCMP(r_dst, r_src)    ((Inst){ .opcode = OP_FCMP, .dest = (r_dst), .src = (r_src) })
    #define INST_I2F(r_dst, r_src)     ((Inst){ .opcode = OP_I2F, .dest = (r_dst), .src = (r_src) })
    #define INST_F2I(r_dst, r_src)     ((Inst){ .opcode = OP_F2I, .dest = (r_dst), .src = (r_src) })
#endif

#define COUNTOF(arr) (sizeof(arr) / sizeof((arr)[0]))

#define MAX_STRING_TABLE_SIZE 1024
#define MAX_EXCEPTION_TABLE_SIZE 256
#define SEC_EXCEPTIONS 0x45584350u

enum VMOpcodes {
    OP_NOP = 0x00,
    OP_MOV,       // Reg = Imm
    OP_MOVR,      // Reg = Reg
    OP_MOVPC,     // Reg = PC
    OP_ADD,       // Reg += Reg
    OP_ADDI,      // Reg += Imm
    OP_SUB,       // Reg -= Reg
    OP_SUBI,      // Reg -= Imm
    OP_MUL,       // Reg *= Reg
    OP_MULI,      // Reg *= Imm
    OP_DIV,       // Reg /= Reg
    OP_DIVI,      // Reg /= Imm
    OP_MOD,       // Reg %= Reg
    OP_AND,       // Reg &= Reg
    OP_OR,        // Reg |= Reg
    OP_XOR,       // Reg ^= Reg
    OP_NOT,       // Reg = ~Reg
    OP_SHR,       // Reg >>= Imm
    OP_SHL,       // Reg <<= Imm
    OP_SHRR,      // Reg >>= Reg
    OP_SHLR,      // Reg <<= Reg
    OP_CMP,       // Compare Reg, Reg
    OP_CMPI,      // Compare Reg, Imm
    OP_JMP,       // Absolute Jump
    OP_JMPO,      // PC-Relative Jump (PC + imm)
    OP_JZ,        // Jump if Zero
    OP_JNZ,       // Jump if Not Zero
    OP_JLT,       // Jump if Less Than
    OP_JGT,       // Jump if Greater Than
    OP_JZO,       // Jump if Zero (PC-relative)
    OP_JNZO,      // Jump if Not Zero (PC-relative)
    OP_JLTO,      // Jump if Less Than (PC-relative)
    OP_JGTO,      // Jump if Greater Than (PC-relative)
    OP_PUSH,      // Stack Push Reg
    OP_PUSHI,     // Stack Push Imm
    OP_POP,       // Stack Pop Reg
    OP_CALL,      // Absolute Call
    OP_CALLR,     // Relative Call
    OP_RET,       // Return
    OP_LOAD,      // Reg = RAM[Reg + Imm]
    OP_LOAD_PC,   // Reg = RAM[PC_offset + Imm] (Position Independent Load)
    OP_STORE,     // RAM[Reg + Imm] = Reg
    OP_LOADB,     // Reg = RAM[Reg + Imm] (1 byte)
    OP_LOADB_PC,  // Reg = RAM[PC_offset + Imm] (1 byte, PIE)
    OP_STOREB,    // RAM[Reg + Imm] = Reg (1 byte)
    OP_SYS,       // System Call
    OP_GETFP,
    OP_SETFP,
    OP_LDF,
    OP_STF,
    OP_LDFB,
    OP_STFB,
    OP_CALL_REG,
    OP_JMP_REG,
    OP_PUSHM,
    OP_POPM,
    OP_SAR,
    OP_SDIV,
    OP_SMOD,
#ifndef NOSRY_NO_FLOAT
    OP_FADD,
    OP_FSUB,
    OP_FMUL,
    OP_FDIV,
    OP_FCMP,
    OP_I2F,
    OP_F2I,
#endif
    OP_LEA,
    OP_MEMCPY,
    OP_MEMSET,
    OP_THROW,
    OP_HALT = 0xFF
};

// Fault codes for the fault handler
enum VMFaultCode {
    VM_FAULT_NONE = 0,
    VM_FAULT_DIV_BY_ZERO,
    VM_FAULT_MOD_BY_ZERO,
    VM_FAULT_CALL_STACK_OVERFLOW,
    VM_FAULT_CALL_STACK_UNDERFLOW,
    VM_FAULT_INVALID_OPCODE,
    VM_FAULT_UNHANDLED_SYSCALL,
    VM_FAULT_OUT_OF_BOUNDS,     /* memory access outside RAM/ROM */
    VM_FAULT_BAD_REGISTER,      /* register index >= MAX_REGS */
    VM_FAULT_STACK_OVERFLOW,    /* data stack push when full */
    VM_FAULT_STACK_UNDERFLOW,   /* data stack pop when empty */
    VM_FAULT_INVALID_SHIFT,
    VM_FAULT_FLOAT_CONVERSION,
    VM_FAULT_UNHANDLED_EXCEPTION
};

typedef struct __attribute__((packed)) Inst {
    u8       opcode;
    u8       dest;
    u8       src;
    u8       reserved;
    vsword imm;
} Inst;

typedef struct Memory {
    Inst rom[ROM_SIZE];
    u8   ram[RAM_SIZE];
} Memory;

typedef struct StringTable {
    char *strings[MAX_STRING_TABLE_SIZE];
    u32 count;
} StringTable;

typedef struct VMException {
    vword try_start_pc;
    vword try_end_pc;
    vword catch_pc;
} VMException;

struct VM;
typedef void (*VMSyscallHandler)(struct VM *vm, Memory *mem, u32 sys_code);

// Return 0 to resume execution, non-zero to halt the VM. The hook can
// modify vm state (PC, regs, flags) before resuming
typedef int  (*VMFaultHandler)(struct VM *vm, Memory *mem, int fault_code, const char *message);

typedef struct VM {
    vword regs[MAX_REGS];
    vword flags;
    vword stack[MAX_STACK_SIZE];
    vword call_stack[MAX_STACK_SIZE];
    vword fp_stack[MAX_STACK_SIZE];
    vword PC;
    vword SP;
    vword CSP;
    vword FPCSP;
    vword FP;
    Inst current_inst;
    int is_running;
    VMSyscallHandler syscall_handler;
    VMFaultHandler   fault_handler;
    int last_fault; // fault code from most recent VM_fault()
    StringTable str_table;
    VMException exceptions[MAX_EXCEPTION_TABLE_SIZE];
    u32 exception_count;
} VM;

#pragma pack(push, 1)
typedef struct __attribute__((packed)) VMHeader {
    u32 magic;
    u32 version;
    vword inst_count;
    vword data_size;
} VMHeader;
#pragma pack(pop)

static inline int VM_register_str(VM *vm, const char *str) {
    if (!vm || !str) return -1;
    if (vm->str_table.count >= MAX_STRING_TABLE_SIZE) return -1;
    size_t len = strlen(str);
    char *copy = (char *)GLUEMALLOC(len + 1);
    if (!copy) return -1;
    memcpy(copy, str, len + 1);
    u32 id = vm->str_table.count;
    vm->str_table.strings[id] = copy;
    vm->str_table.count++;
    return (int)id;
}

static inline void VM_clear_strings(VM *vm) {
    if (!vm) return;
    for (u32 i = 0; i < vm->str_table.count; i++) {
        GLUEFREE(vm->str_table.strings[i]);
        vm->str_table.strings[i] = NULL;
    }
    vm->str_table.count = 0;
}

static inline const char *VM_get_string(const VM *vm, u32 id) {
    if (!vm || id >= vm->str_table.count) return NULL;
    return vm->str_table.strings[id];
}

static inline void VM_set_fault_handler(VM *vm, VMFaultHandler handler) {
    if (vm) vm->fault_handler = handler;
}

static inline int VM_last_fault(const VM *vm) {
    return vm ? vm->last_fault : VM_FAULT_NONE;
}

static inline int VM_add_exception(VM *vm, vword try_start_pc, vword try_end_pc, vword catch_pc) {
    if (!vm || vm->exception_count >= MAX_EXCEPTION_TABLE_SIZE || try_start_pc >= try_end_pc) return -1;
    vm->exceptions[vm->exception_count++] = (VMException){ .try_start_pc = try_start_pc, .try_end_pc = try_end_pc, .catch_pc = catch_pc };
    return 0;
}

static inline void VM_reset(VM *vm, Memory *mem) {
    if (!vm || !mem) return;
    vm->PC = 0;
    vm->flags = 0;
    vm->SP = MAX_STACK_SIZE;
    vm->CSP = MAX_STACK_SIZE;
    vm->FPCSP = MAX_STACK_SIZE;
    vm->FP = 0;
    vm->is_running = 1;
    vm->syscall_handler = NULL;
    vm->fault_handler = NULL;
    vm->last_fault = VM_FAULT_NONE;
    StringTable new_str_tbl = {0};
    vm->str_table = new_str_tbl;
    vm->exception_count = 0;
    memset(vm->exceptions, 0, sizeof(vm->exceptions));
    memset(vm->regs, 0, sizeof(vm->regs));
    memset(vm->stack, 0, sizeof(vm->stack));
    memset(vm->call_stack, 0, sizeof(vm->call_stack));
    memset(vm->fp_stack, 0, sizeof(vm->fp_stack));
    vm->current_inst = (Inst){0};
    memset(mem->rom, 0, sizeof(mem->rom));
    memset(mem->ram, 0, sizeof(mem->ram));
}

static inline int VM_fault(VM *vm, Memory *mem, int fault_code, const char *fmt, ...) {
    (void)mem;
    if (!vm) return fault_code;
    vm->last_fault = fault_code;
    char msg[256];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(msg, sizeof(msg), fmt, ap);
    va_end(ap);
    if (vm->fault_handler) {
        if (vm->fault_handler(vm, mem, fault_code, msg) == 0) return 0;
    } else {
        PRINTF("Fault: %s\n", msg);
    }
    vm->is_running = 0;
    return fault_code;
}

static inline int VM_calc_addr(vword base, vsword offset, vword *out) {
    if (!out) return -1;
    if (offset < 0) {
        vword magnitude = (vword)(-(offset + 1)) + 1;
        if (base < magnitude) return -1;
        *out = base - magnitude;
    } else {
        if (base > (vword)-1 - (vword)offset) return -1;
        *out = base + (vword)offset;
    }
    return 0;
}

static inline int VM_check_range(vword addr, vword length) {
    return addr <= (vword)RAM_SIZE && length <= (vword)RAM_SIZE - addr;
}

#ifndef NOSRY_NO_FLOAT
static inline vfloat VM_reg_to_float(vword value) {
    vfloat result;
    memcpy(&result, &value, sizeof(result));
    return result;
}

static inline vword VM_float_to_reg(vfloat value) {
    vword result = 0;
    memcpy(&result, &value, sizeof(value));
    return result;
}
#endif

/* Adding a new opcode:
 *   1. add the new op to VMOpcodes
 *   2. add a VMOP(OP_XXX) line in VM_DISPATCH_TABLE
 *   3. add a handler like: op_OP_XXX: ... goto vm_fetch;
 */

#define VM_DISPATCH_TABLE \
    VMOP(OP_NOP) \
    VMOP(OP_MOV) \
    VMOP(OP_MOVR) \
    VMOP(OP_MOVPC) \
    VMOP(OP_ADD) \
    VMOP(OP_ADDI) \
    VMOP(OP_SUB) \
    VMOP(OP_SUBI) \
    VMOP(OP_MUL) \
    VMOP(OP_MULI) \
    VMOP(OP_DIV) \
    VMOP(OP_DIVI) \
    VMOP(OP_MOD) \
    VMOP(OP_AND) \
    VMOP(OP_OR) \
    VMOP(OP_XOR) \
    VMOP(OP_NOT) \
    VMOP(OP_SHR) \
    VMOP(OP_SHL) \
    VMOP(OP_SHRR) \
    VMOP(OP_SHLR) \
    VMOP(OP_CMP) \
    VMOP(OP_CMPI) \
    VMOP(OP_JMP) \
    VMOP(OP_JMPO) \
    VMOP(OP_JZ) \
    VMOP(OP_JNZ) \
    VMOP(OP_JLT) \
    VMOP(OP_JGT) \
    VMOP(OP_JZO) \
    VMOP(OP_JNZO) \
    VMOP(OP_JLTO) \
    VMOP(OP_JGTO) \
    VMOP(OP_PUSH) \
    VMOP(OP_PUSHI) \
    VMOP(OP_POP) \
    VMOP(OP_CALL) \
    VMOP(OP_CALLR) \
    VMOP(OP_RET) \
    VMOP(OP_LOAD) \
    VMOP(OP_LOAD_PC) \
    VMOP(OP_STORE) \
    VMOP(OP_LOADB) \
    VMOP(OP_LOADB_PC) \
    VMOP(OP_STOREB) \
    VMOP(OP_SYS) \
    VMOP(OP_GETFP) \
    VMOP(OP_SETFP) \
    VMOP(OP_LDF) \
    VMOP(OP_STF) \
    VMOP(OP_LDFB) \
    VMOP(OP_STFB) \
    VMOP(OP_CALL_REG) \
    VMOP(OP_JMP_REG) \
    VMOP(OP_PUSHM) \
    VMOP(OP_POPM) \
    VMOP(OP_SAR) \
    VMOP(OP_SDIV) \
    VMOP(OP_SMOD) \
    VMOP(OP_LEA) \
    VMOP(OP_MEMCPY) \
    VMOP(OP_MEMSET) \
    VMOP(OP_THROW) \
    VMOP(OP_FADD) \
    VMOP(OP_FSUB) \
    VMOP(OP_FMUL) \
    VMOP(OP_FDIV) \
    VMOP(OP_FCMP) \
    VMOP(OP_I2F) \
    VMOP(OP_F2I)

static inline int VM_run(VM *vm, const Inst *program, size_t progsize, Memory *mem) {
    if (!vm || !program || !progsize || !mem) return -1;
    if (progsize > ROM_SIZE || vm->SP > MAX_STACK_SIZE || vm->CSP > MAX_STACK_SIZE || vm->FPCSP > MAX_STACK_SIZE) return -1;
    memcpy(mem->rom, program, sizeof(Inst) * progsize);
    void *vm_dispatch[256];
    for (size_t i = 0; i < COUNTOF(vm_dispatch); i++) vm_dispatch[i] = &&vm_default;
#define VMOP(op) vm_dispatch[op] = &&op_##op;
    VM_DISPATCH_TABLE
#undef VMOP
    register vword *regs = vm->regs;
    register vword flags = vm->flags;
    register vword pc = vm->PC;
    register vword sp = vm->SP;
    register vword csp = vm->CSP;
    register vword fpcsp = vm->FPCSP;
    register vword fp = vm->FP;
    Inst inst = {0};
#define VM_SYNC_STATE() do { vm->PC = pc; vm->flags = flags; vm->SP = sp; vm->CSP = csp; vm->FPCSP = fpcsp; vm->FP = fp; vm->current_inst = inst; } while (0)
#define VM_FAULT_AND_CONTINUE(code, ...) do { VM_SYNC_STATE(); VM_fault(vm, mem, (code), __VA_ARGS__); pc = vm->PC; flags = vm->flags; sp = vm->SP; csp = vm->CSP; fpcsp = vm->FPCSP; fp = vm->FP; if (!vm->is_running) goto vm_exit; goto vm_fetch; } while (0)
#define VM_UPDATE_FLAGS(val) do { flags = 0; if ((val) == 0) flags |= FLAG_ZERO; if ((vsword)(val) < 0) flags |= FLAG_NEGATIVE; } while (0)
#define VM_CHECK_REG(r) do { if ((r) >= MAX_REGS) VM_FAULT_AND_CONTINUE(VM_FAULT_BAD_REGISTER, "Invalid register %u", (unsigned)(r)); } while (0)
#define VM_CHECK_RAM(addr, len, opname) do { if (!VM_check_range((addr), (len))) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, opname " out of bounds"); } while (0)

vm_fetch:
    if (!vm->is_running || pc >= (vword)progsize) goto vm_exit;
    inst = mem->rom[pc++];
    goto *vm_dispatch[inst.opcode];

op_OP_NOP:
    goto vm_fetch;

op_OP_MOV:
    VM_CHECK_REG(inst.dest);
    regs[inst.dest] = (vword)inst.imm;
    goto vm_fetch;

op_OP_MOVR:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    regs[inst.dest] = regs[inst.src];
    goto vm_fetch;

op_OP_MOVPC:
    VM_CHECK_REG(inst.dest);
    regs[inst.dest] = pc;
    goto vm_fetch;

op_OP_ADD:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    regs[inst.dest] += regs[inst.src];
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_ADDI:
    VM_CHECK_REG(inst.dest);
    regs[inst.dest] += (vword)inst.imm;
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_SUB:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    regs[inst.dest] -= regs[inst.src];
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_SUBI:
    VM_CHECK_REG(inst.dest);
    regs[inst.dest] -= (vword)inst.imm;
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_MUL:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    regs[inst.dest] *= regs[inst.src];
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_MULI:
    VM_CHECK_REG(inst.dest);
    regs[inst.dest] *= (vword)inst.imm;
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_DIV:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    if (!regs[inst.src]) VM_FAULT_AND_CONTINUE(VM_FAULT_DIV_BY_ZERO, "Div by 0");
    regs[inst.dest] /= regs[inst.src];
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_DIVI:
    VM_CHECK_REG(inst.dest);
    if (!inst.imm) VM_FAULT_AND_CONTINUE(VM_FAULT_DIV_BY_ZERO, "Div by 0");
    regs[inst.dest] /= (vword)inst.imm;
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_MOD:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    if (!regs[inst.src]) VM_FAULT_AND_CONTINUE(VM_FAULT_MOD_BY_ZERO, "Mod by 0");
    regs[inst.dest] %= regs[inst.src];
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_AND:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    regs[inst.dest] &= regs[inst.src];
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_OR:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    regs[inst.dest] |= regs[inst.src];
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_XOR:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    regs[inst.dest] ^= regs[inst.src];
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_NOT:
    VM_CHECK_REG(inst.dest);
    regs[inst.dest] = ~regs[inst.dest];
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_SHR:
    VM_CHECK_REG(inst.dest);
    if (inst.imm < 0 || (vword)inst.imm >= sizeof(vword) * 8) VM_FAULT_AND_CONTINUE(VM_FAULT_INVALID_SHIFT, "Invalid shift amount");
    regs[inst.dest] >>= (unsigned)inst.imm;
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_SHL:
    VM_CHECK_REG(inst.dest);
    if (inst.imm < 0 || (vword)inst.imm >= sizeof(vword) * 8) VM_FAULT_AND_CONTINUE(VM_FAULT_INVALID_SHIFT, "Invalid shift amount");
    regs[inst.dest] <<= (unsigned)inst.imm;
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_SHRR:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    regs[inst.dest] >>= (unsigned)(regs[inst.src] & (sizeof(vword) * 8 - 1));
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_SHLR:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    regs[inst.dest] <<= (unsigned)(regs[inst.src] & (sizeof(vword) * 8 - 1));
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_CMP:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    VM_UPDATE_FLAGS((vword)((vsword)regs[inst.dest] - (vsword)regs[inst.src]));
    goto vm_fetch;

op_OP_CMPI:
    VM_CHECK_REG(inst.dest);
    VM_UPDATE_FLAGS((vword)((vsword)regs[inst.dest] - inst.imm));
    goto vm_fetch;

op_OP_JMP:
    if (inst.imm < 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "Negative jump target");
    pc = (vword)inst.imm;
    goto vm_fetch;

op_OP_JMPO:
    if (VM_calc_addr(pc, inst.imm, &pc) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "Relative jump overflow");
    goto vm_fetch;

op_OP_JZ:
    if (flags & FLAG_ZERO) { if (inst.imm < 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "Negative jump target"); pc = (vword)inst.imm; }
    goto vm_fetch;

op_OP_JNZ:
    if (!(flags & FLAG_ZERO)) { if (inst.imm < 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "Negative jump target"); pc = (vword)inst.imm; }
    goto vm_fetch;

op_OP_JLT:
    if (flags & FLAG_NEGATIVE) { if (inst.imm < 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "Negative jump target"); pc = (vword)inst.imm; }
    goto vm_fetch;

op_OP_JGT:
    if (!(flags & (FLAG_ZERO | FLAG_NEGATIVE))) { if (inst.imm < 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "Negative jump target"); pc = (vword)inst.imm; }
    goto vm_fetch;

op_OP_JZO:
    if (flags & FLAG_ZERO) { if (VM_calc_addr(pc, inst.imm, &pc) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "Relative jump overflow"); }
    goto vm_fetch;

op_OP_JNZO:
    if (!(flags & FLAG_ZERO)) { if (VM_calc_addr(pc, inst.imm, &pc) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "Relative jump overflow"); }
    goto vm_fetch;

op_OP_JLTO:
    if (flags & FLAG_NEGATIVE) { if (VM_calc_addr(pc, inst.imm, &pc) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "Relative jump overflow"); }
    goto vm_fetch;

op_OP_JGTO:
    if (!(flags & (FLAG_ZERO | FLAG_NEGATIVE))) { if (VM_calc_addr(pc, inst.imm, &pc) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "Relative jump overflow"); }
    goto vm_fetch;

op_OP_PUSH:
    VM_CHECK_REG(inst.src);
    if (sp == 0) VM_FAULT_AND_CONTINUE(VM_FAULT_STACK_OVERFLOW, "Stack Overflow");
    vm->stack[--sp] = regs[inst.src];
    goto vm_fetch;

op_OP_PUSHI:
    if (sp == 0) VM_FAULT_AND_CONTINUE(VM_FAULT_STACK_OVERFLOW, "Stack Overflow");
    vm->stack[--sp] = (vword)inst.imm;
    goto vm_fetch;

op_OP_POP:
    VM_CHECK_REG(inst.dest);
    if (sp == MAX_STACK_SIZE) VM_FAULT_AND_CONTINUE(VM_FAULT_STACK_UNDERFLOW, "Stack Underflow");
    regs[inst.dest] = vm->stack[sp++];
    goto vm_fetch;

op_OP_PUSHM: {
    vword mask = (vword)inst.imm;
    unsigned count = 0;
    for (unsigned i = 0; i < MAX_REGS && i < sizeof(vword) * 8; i++) if (mask & ((vword)1 << i)) count++;
    if (count > sp) VM_FAULT_AND_CONTINUE(VM_FAULT_STACK_OVERFLOW, "PUSHM stack overflow");
    for (unsigned i = 0; i < MAX_REGS && i < sizeof(vword) * 8; i++) if (mask & ((vword)1 << i)) vm->stack[--sp] = regs[i];
    goto vm_fetch;
}

op_OP_POPM: {
    vword mask = (vword)inst.imm;
    unsigned count = 0;
    for (unsigned i = 0; i < MAX_REGS && i < sizeof(vword) * 8; i++) if (mask & ((vword)1 << i)) count++;
    if (count > MAX_STACK_SIZE - sp) VM_FAULT_AND_CONTINUE(VM_FAULT_STACK_UNDERFLOW, "POPM stack underflow");
    for (unsigned i = MAX_REGS < sizeof(vword) * 8 ? MAX_REGS : sizeof(vword) * 8; i > 0; i--) if (mask & ((vword)1 << (i - 1))) regs[i - 1] = vm->stack[sp++];
    goto vm_fetch;
}

op_OP_CALL:
    if (inst.imm < 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "Negative call target");
    if (csp == 0 || fpcsp == 0) VM_FAULT_AND_CONTINUE(VM_FAULT_CALL_STACK_OVERFLOW, "Call Stack Overflow");
    vm->call_stack[--csp] = pc;
    vm->fp_stack[--fpcsp] = fp;
    pc = (vword)inst.imm;
    goto vm_fetch;

op_OP_CALLR:
    if (csp == 0 || fpcsp == 0) VM_FAULT_AND_CONTINUE(VM_FAULT_CALL_STACK_OVERFLOW, "Call Stack Overflow");
    vm->call_stack[--csp] = pc;
    vm->fp_stack[--fpcsp] = fp;
    if (VM_calc_addr(pc, inst.imm, &pc) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "Relative call overflow");
    goto vm_fetch;

op_OP_CALL_REG:
    VM_CHECK_REG(inst.src);
    if (csp == 0 || fpcsp == 0) VM_FAULT_AND_CONTINUE(VM_FAULT_CALL_STACK_OVERFLOW, "Call Stack Overflow");
    vm->call_stack[--csp] = pc;
    vm->fp_stack[--fpcsp] = fp;
    pc = regs[inst.src];
    goto vm_fetch;

op_OP_RET:
    if (csp == MAX_STACK_SIZE || fpcsp == MAX_STACK_SIZE) VM_FAULT_AND_CONTINUE(VM_FAULT_CALL_STACK_UNDERFLOW, "Call Stack Underflow");
    pc = vm->call_stack[csp++];
    fp = vm->fp_stack[fpcsp++];
    goto vm_fetch;

op_OP_JMP_REG:
    VM_CHECK_REG(inst.src);
    pc = regs[inst.src];
    goto vm_fetch;

op_OP_GETFP:
    VM_CHECK_REG(inst.dest);
    regs[inst.dest] = fp;
    goto vm_fetch;

op_OP_SETFP:
    VM_CHECK_REG(inst.src);
    fp = regs[inst.src];
    goto vm_fetch;

op_OP_LOAD:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    { vword addr; if (VM_calc_addr(regs[inst.src], inst.imm, &addr) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "LOAD address overflow"); VM_CHECK_RAM(addr, sizeof(vword), "LOAD"); memcpy(&regs[inst.dest], &mem->ram[addr], sizeof(vword)); }
    goto vm_fetch;

op_OP_LOAD_PC:
    VM_CHECK_REG(inst.dest);
    { vword base = (pc > (vword)-1 / sizeof(Inst)) ? (vword)-1 : pc * sizeof(Inst); vword addr; if (base == (vword)-1 || VM_calc_addr(base, inst.imm, &addr) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "LOAD_PC address overflow"); VM_CHECK_RAM(addr, sizeof(vword), "LOAD_PC"); memcpy(&regs[inst.dest], &mem->ram[addr], sizeof(vword)); }
    goto vm_fetch;

op_OP_STORE:
    VM_CHECK_REG(inst.src);
    VM_CHECK_REG(inst.dest);
    { vword addr; if (VM_calc_addr(regs[inst.dest], inst.imm, &addr) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "STORE address overflow"); VM_CHECK_RAM(addr, sizeof(vword), "STORE"); memcpy(&mem->ram[addr], &regs[inst.src], sizeof(vword)); }
    goto vm_fetch;

op_OP_LOADB:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    { vword addr; if (VM_calc_addr(regs[inst.src], inst.imm, &addr) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "LOADB address overflow"); VM_CHECK_RAM(addr, 1, "LOADB"); regs[inst.dest] = mem->ram[addr]; }
    goto vm_fetch;

op_OP_LOADB_PC:
    VM_CHECK_REG(inst.dest);
    { vword base = (pc > (vword)-1 / sizeof(Inst)) ? (vword)-1 : pc * sizeof(Inst); vword addr; if (base == (vword)-1 || VM_calc_addr(base, inst.imm, &addr) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "LOADB_PC address overflow"); VM_CHECK_RAM(addr, 1, "LOADB_PC"); regs[inst.dest] = mem->ram[addr]; }
    goto vm_fetch;

op_OP_STOREB:
    VM_CHECK_REG(inst.src);
    VM_CHECK_REG(inst.dest);
    { vword addr; if (VM_calc_addr(regs[inst.dest], inst.imm, &addr) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "STOREB address overflow"); VM_CHECK_RAM(addr, 1, "STOREB"); mem->ram[addr] = (u8)regs[inst.src]; }
    goto vm_fetch;

op_OP_LDF:
    VM_CHECK_REG(inst.dest);
    { vword addr; if (VM_calc_addr(fp, inst.imm, &addr) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "LDF address overflow"); VM_CHECK_RAM(addr, sizeof(vword), "LDF"); memcpy(&regs[inst.dest], &mem->ram[addr], sizeof(vword)); }
    goto vm_fetch;

op_OP_STF:
    VM_CHECK_REG(inst.src);
    { vword addr; if (VM_calc_addr(fp, inst.imm, &addr) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "STF address overflow"); VM_CHECK_RAM(addr, sizeof(vword), "STF"); memcpy(&mem->ram[addr], &regs[inst.src], sizeof(vword)); }
    goto vm_fetch;

op_OP_LDFB:
    VM_CHECK_REG(inst.dest);
    { vword addr; if (VM_calc_addr(fp, inst.imm, &addr) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "LDFB address overflow"); VM_CHECK_RAM(addr, 1, "LDFB"); regs[inst.dest] = mem->ram[addr]; }
    goto vm_fetch;

op_OP_STFB:
    VM_CHECK_REG(inst.src);
    { vword addr; if (VM_calc_addr(fp, inst.imm, &addr) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "STFB address overflow"); VM_CHECK_RAM(addr, 1, "STFB"); mem->ram[addr] = (u8)regs[inst.src]; }
    goto vm_fetch;

op_OP_LEA:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    if (VM_calc_addr(regs[inst.src], inst.imm, &regs[inst.dest]) != 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "LEA address overflow");
    goto vm_fetch;

op_OP_MEMCPY:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    if (inst.imm < 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "MEMCPY negative length");
    VM_CHECK_RAM(regs[inst.dest], (vword)inst.imm, "MEMCPY destination");
    VM_CHECK_RAM(regs[inst.src], (vword)inst.imm, "MEMCPY source");
    memmove(&mem->ram[regs[inst.dest]], &mem->ram[regs[inst.src]], (size_t)inst.imm);
    goto vm_fetch;

op_OP_MEMSET:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    if (inst.imm < 0) VM_FAULT_AND_CONTINUE(VM_FAULT_OUT_OF_BOUNDS, "MEMSET negative length");
    VM_CHECK_RAM(regs[inst.dest], (vword)inst.imm, "MEMSET");
    memset(&mem->ram[regs[inst.dest]], (int)(u8)regs[inst.src], (size_t)inst.imm);
    goto vm_fetch;

op_OP_SAR:
    VM_CHECK_REG(inst.dest);
    if (inst.imm < 0 || (vword)inst.imm >= sizeof(vword) * 8) VM_FAULT_AND_CONTINUE(VM_FAULT_INVALID_SHIFT, "Invalid arithmetic shift amount");
    { unsigned shift = (unsigned)inst.imm; vsword value = (vsword)regs[inst.dest]; if (shift) { vword shifted = regs[inst.dest] >> shift; if (value < 0) shifted |= (~(vword)0) << (sizeof(vword) * 8 - shift); regs[inst.dest] = shifted; } }
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_SDIV:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    { vsword a = (vsword)regs[inst.dest], b = (vsword)regs[inst.src]; if (!b) VM_FAULT_AND_CONTINUE(VM_FAULT_DIV_BY_ZERO, "Signed div by 0"); if (a == (vsword)((vword)1 << (sizeof(vword) * 8 - 1)) && b == -1) regs[inst.dest] = (vword)a; else regs[inst.dest] = (vword)(a / b); }
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_SMOD:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    { vsword a = (vsword)regs[inst.dest], b = (vsword)regs[inst.src]; if (!b) VM_FAULT_AND_CONTINUE(VM_FAULT_MOD_BY_ZERO, "Signed mod by 0"); if (a == (vsword)((vword)1 << (sizeof(vword) * 8 - 1)) && b == -1) regs[inst.dest] = 0; else regs[inst.dest] = (vword)(a % b); }
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

#ifndef NOSRY_NO_FLOAT
op_OP_FADD:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    regs[inst.dest] = VM_float_to_reg(VM_reg_to_float(regs[inst.dest]) + VM_reg_to_float(regs[inst.src]));
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_FSUB:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    regs[inst.dest] = VM_float_to_reg(VM_reg_to_float(regs[inst.dest]) - VM_reg_to_float(regs[inst.src]));
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_FMUL:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    regs[inst.dest] = VM_float_to_reg(VM_reg_to_float(regs[inst.dest]) * VM_reg_to_float(regs[inst.src]));
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_FDIV:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    if (VM_reg_to_float(regs[inst.src]) == (vfloat)0) VM_FAULT_AND_CONTINUE(VM_FAULT_DIV_BY_ZERO, "Floating-point div by 0");
    regs[inst.dest] = VM_float_to_reg(VM_reg_to_float(regs[inst.dest]) / VM_reg_to_float(regs[inst.src]));
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_FCMP:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    { vfloat a = VM_reg_to_float(regs[inst.dest]), b = VM_reg_to_float(regs[inst.src]); flags = 0; if (a == b) flags |= FLAG_ZERO; if (a < b) flags |= FLAG_NEGATIVE; }
    goto vm_fetch;

op_OP_I2F:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    regs[inst.dest] = VM_float_to_reg((vfloat)(vsword)regs[inst.src]);
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;

op_OP_F2I:
    VM_CHECK_REG(inst.dest);
    VM_CHECK_REG(inst.src);
    { vfloat value = VM_reg_to_float(regs[inst.src]); if (!isfinite(value) || value > (vfloat)((vsword)((vword)1 << (sizeof(vword) * 8 - 1)) - 1) || value < (vfloat)(vsword)((vword)1 << (sizeof(vword) * 8 - 1))) VM_FAULT_AND_CONTINUE(VM_FAULT_FLOAT_CONVERSION, "Float-to-integer conversion out of range"); regs[inst.dest] = (vword)(vsword)value; }
    VM_UPDATE_FLAGS(regs[inst.dest]);
    goto vm_fetch;
#endif

op_OP_THROW:
    VM_CHECK_REG(inst.src);
    VM_SYNC_STATE();
    { vword throw_pc = pc - 1; int handled = 0; for (u32 i = vm->exception_count; i > 0; i--) { VMException *ex = &vm->exceptions[i - 1]; if (throw_pc >= ex->try_start_pc && throw_pc < ex->try_end_pc) { regs[0] = regs[inst.src]; pc = ex->catch_pc; flags = 0; VM_SYNC_STATE(); handled = 1; break; } } if (!handled) VM_FAULT_AND_CONTINUE(VM_FAULT_UNHANDLED_EXCEPTION, "Unhandled exception at PC=" FMT_WORD_HEX, throw_pc); }
    goto vm_fetch;

op_OP_SYS:
    VM_SYNC_STATE();
    if (vm->syscall_handler) {
        vm->syscall_handler(vm, mem, (u32)inst.imm);
    } else {
        switch (inst.imm) {
            case 1: putchar((char)vm->regs[0]); break;
            case 2:
                if (vm->regs[0] < vm->str_table.count) {
                    PRINTF("%s", VM_get_string(vm, (u32)vm->regs[0]));
                } else {
                    VM_fault(vm, mem, VM_FAULT_OUT_OF_BOUNDS, "SYS 2: bad string id");
                }
                break;
            default:
                VM_fault(vm, mem, VM_FAULT_UNHANDLED_SYSCALL, "Unhandled Syscall %d (No handler set)", (int)inst.imm);
                break;
        }
    }
    pc = vm->PC; flags = vm->flags; sp = vm->SP; csp = vm->CSP; fpcsp = vm->FPCSP; fp = vm->FP;
    if (!vm->is_running) goto vm_exit;
    goto vm_fetch;

vm_default:
    if (inst.opcode == OP_HALT) {
        VM_SYNC_STATE();
        vm->is_running = 0;
        PRINTF("\n--- VM Halted ---\n");
        for (int i = 0; i < MAX_REGS; i++) PRINTF("R%-2d: 0x" FMT_WORD_HEX " (" FMT_WORD_DEC ")\n", i, vm->regs[i], vm->regs[i]);
        goto vm_exit;
    }
    VM_SYNC_STATE();
    VM_fault(vm, mem, VM_FAULT_INVALID_OPCODE, "Invalid Opcode 0x%02X at PC=0x" FMT_WORD_HEX, inst.opcode, pc - 1);
    pc = vm->PC; flags = vm->flags; sp = vm->SP; csp = vm->CSP; fpcsp = vm->FPCSP; fp = vm->FP;
    if (!vm->is_running) goto vm_exit;
    goto vm_fetch;

vm_exit:
    VM_SYNC_STATE();
    return vm->is_running ? 0 : -1;

#undef VM_SYNC_STATE
#undef VM_FAULT_AND_CONTINUE
#undef VM_UPDATE_FLAGS
#undef VM_CHECK_REG
#undef VM_CHECK_RAM
}

static inline int VM_export_stream(VM *vm, FILESTRUCT *f, const Inst *program, size_t prog_len, const void *data_bytes, size_t data_size) {
    if (!vm || !f || !program || prog_len > ROM_SIZE || (data_size && !data_bytes) || vm->str_table.count > MAX_STRING_TABLE_SIZE || vm->exception_count > MAX_EXCEPTION_TABLE_SIZE) return -1;
    VMHeader header = { .magic = VM_MAGIC, .version = VM_VERSION, .inst_count = (vword)prog_len, .data_size = (vword)data_size };
    if (WRITFILE(&header, sizeof(VMHeader), 1, f) != 1) return -1;
    if (WRITFILE(&vm->str_table.count, sizeof(u32), 1, f) != 1) return -1;
    for (u32 i = 0; i < vm->str_table.count; i++) {
        if (!vm->str_table.strings[i]) return -1;
        size_t slen = strlen(vm->str_table.strings[i]);
        if (slen > UINT32_MAX) return -1;
        u32 len = (u32)slen;
        if (WRITFILE(&len, sizeof(u32), 1, f) != 1) return -1;
        if (len && WRITFILE(vm->str_table.strings[i], sizeof(char), len, f) != len) return -1;
    }
    if (WRITFILE(program, sizeof(Inst), prog_len, f) != prog_len) return -1;
    if (data_size && WRITFILE(data_bytes, 1, data_size, f) != data_size) return -1;
    if (WRITFILE(&(u32){SEC_EXCEPTIONS}, sizeof(u32), 1, f) != 1) return -1;
    if (WRITFILE(&vm->exception_count, sizeof(u32), 1, f) != 1) return -1;
    if (vm->exception_count && WRITFILE(vm->exceptions, sizeof(VMException), vm->exception_count, f) != vm->exception_count) return -1;
    return 0;
}

static inline int VM_import_stream(VM *vm, FILESTRUCT *f, Memory *mem, size_t *out_prog_len, vword actual_data_vaddr) {
    if (!vm || !f || !mem) return -1;
    VMHeader header;
    if (READFILE(&header, sizeof(VMHeader), 1, f) != 1) return -1;
    if (header.magic != VM_MAGIC && header.magic != 0x4E4F5259) return -1;
    if (header.inst_count > ROM_SIZE || header.inst_count > SIZE_MAX / sizeof(Inst) || header.data_size > SIZE_MAX || actual_data_vaddr > RAM_SIZE || header.data_size > RAM_SIZE - actual_data_vaddr) return -1;
    u32 str_count = 0;
    if (READFILE(&str_count, sizeof(u32), 1, f) != 1 || str_count > MAX_STRING_TABLE_SIZE) return -1;
    VM_clear_strings(vm);
    for (u32 i = 0; i < str_count; i++) {
        u32 len = 0;
        if (READFILE(&len, sizeof(u32), 1, f) != 1) return -1;
        char *s = (char *)GLUEMALLOC((size_t)len + 1);
        if (!s) return -1;
        if (len && READFILE(s, sizeof(char), len, f) != len) { GLUEFREE(s); return -1; }
        s[len] = '\0';
        int id = VM_register_str(vm, s);
        GLUEFREE(s);
        if (id < 0) return -1;
    }
    if (READFILE(mem->rom, sizeof(Inst), (size_t)header.inst_count, f) != header.inst_count) return -1;
    if (header.data_size && READFILE(mem->ram + actual_data_vaddr, 1, (size_t)header.data_size, f) != header.data_size) return -1;
    vm->exception_count = 0;
    u32 section_magic = 0;
    if (READFILE(&section_magic, sizeof(u32), 1, f) == 1) {
        if (section_magic != SEC_EXCEPTIONS) return -1;
        u32 count = 0;
        if (READFILE(&count, sizeof(u32), 1, f) != 1 || count > MAX_EXCEPTION_TABLE_SIZE) return -1;
        if (count && READFILE(vm->exceptions, sizeof(VMException), count, f) != count) return -1;
        for (u32 i = 0; i < count; i++) {
            if (vm->exceptions[i].try_start_pc >= vm->exceptions[i].try_end_pc || vm->exceptions[i].try_end_pc > header.inst_count || vm->exceptions[i].catch_pc >= header.inst_count) return -1;
        }
        vm->exception_count = count;
    }
    if (out_prog_len) *out_prog_len = (size_t)header.inst_count;
    return 0;
}

static inline int VM_run_file(const char *filename, Memory *mem, VM *vm, vword load_ram_vaddr) {
    FILESTRUCT *f = OPENFILE(filename, "rb");
    if (!f) return -1;
    size_t prog_len = 0;
    if (VM_import_stream(vm, f, mem, &prog_len, load_ram_vaddr) != 0) {
        CLOSFILE(f);
        return -1;
    }
    CLOSFILE(f);
    return VM_run(vm, mem->rom, prog_len, mem);
}

static inline void VM_printf(VM *vm, Memory *mem, int reg_base, int arg_count, const char *fmt) {
    if (!fmt) return;
    int arg_idx = 0;
    const char *p = fmt;
    while (*p) {
        if (*p != '%') {
            putchar(*p++);
            continue;
        }
        p++;
        if (*p == '%') {
            putchar('%');
            p++;
            continue;
        }
        char spec[32];
        int len = 0;
        spec[len++] = '%';
        while (*p && !strchr("diuoxXcspfeEgGaA", *p) && len < 30) spec[len++] = *p++;
        if (*p) {
            char conversion = *p++;
            spec[len++] = conversion;
            spec[len] = '\0';
            if (vm && arg_idx < arg_count && (reg_base + arg_idx) < MAX_REGS) {
                vword raw_val = vm->regs[reg_base + arg_idx++];
                if (conversion == 's') {
                    const char *str = VM_get_string(vm, (u32)raw_val);
                    if (!str && mem && raw_val < RAM_SIZE) str = (const char *)&mem->ram[raw_val];
                    PRINTF(spec, str ? str : "(null)");
                } else if (conversion == 'c') {
                    PRINTF(spec, (char)raw_val);
                } else {
                    PRINTF(spec, raw_val);
                }
            } else {
                PRINTF("%s", spec);
            }
        }
    }
}
#endif // VM_H

