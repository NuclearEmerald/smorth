#ifndef CODEGEN_H
#define CODEGEN_H

#include <nob.h>
#include <interpreter.h>


#ifdef _WIN32
    #define __AR0 "rax" 
    #define __AR1 "rcx" 
    #define __AR2 "rdx" 
    #define __AR3 "r8" 
    #define __AR4 "r9" 
    #define __AR5 "rdi" 
    #define __AR6 "rsi"
#else
    #define __AR0 "rax" 
    #define __AR1 "rdi" 
    #define __AR2 "rsi" 
    #define __AR3 "rcx" 
    #define __AR4 "rdx" 
    #define __AR5 "r8" 
    #define __AR6 "r9"
#endif

#define ASM_REG(reg) __AR##reg


#define PROLOGUE(sb) { sb_append_cstr(sb, "\x55\x48\x89\xE5\x48\x83\xEC\x40"); sb_insert_mov(sb, get_register(1), reg_make_ptr(REG_RBP,-8)); sb_insert_mov(sb, get_register(2), reg_make_ptr(REG_RBP,-16)); sb_insert_mov(sb, get_register(3), reg_make_ptr(REG_RBP,-24)); }
#define EPILOGUE(sb) { sb_insert_mov(sb, reg_make_ptr(REG_RBP,-8), get_register(1)); sb_insert_mov(sb, reg_make_ptr(REG_RBP,-16), get_register(2)); sb_insert_mov(sb, reg_make_ptr(REG_RBP,-24), get_register(3)); sb_append_cstr(sb, "\x48\x83\xC4\x40\x5D"); }


typedef enum
{
    RAX,
    RCX,
    RDX,
    RBP=5,
    RSI,
    RDI,
    R8,
    R9,
}
REGISTERS;

typedef enum
{
    POINTER,
    POINTER8,
    POINTER32,
    REGISTER,
}
REGISTER_TYPES;

typedef struct
{
    uint8_t id;
    REGISTER_TYPES kind;
    union
    {
        int8_t pointer8;
        int32_t pointer32;
    } 
    as;
}
Register;

typedef enum
{
    EQ=0x4,
    NE,
    LT=0xC,
    GE,
    LE,
    GT,
}
COND_FLAGS;

#define REG_RAX (Register){.id=RAX, .kind=REGISTER}
#define REG_RBP (Register){.id=RBP, .kind=REGISTER}

void sb_insert_C_call(String_Builder *sb, void *fp, String_Builder *param_code);
void sb_insert_FORTH_call(String_Builder *sb, Execution_Token *word);
void sb_insert_call(String_Builder *sb, void *fp);
size_t sb_start_rel_call(String_Builder *sb);
void sb_insert_rel_call(String_Builder *sb, size_t jmp_handle);

void sb_insert_ze(String_Builder *sb, Register reg);

void sb_insert_movabs(String_Builder *sb, Register reg, void *v);
void sb_insert_mov(String_Builder *sb, Register src, Register dst);
void sb_insert_cmov(String_Builder *sb, Register src, Register dst, COND_FLAGS cc);
void sb_insert_movabs8(String_Builder *sb, Register reg, void *v);
void sb_insert_mov8(String_Builder *sb, Register src, Register dst);

void sb_insert_inc(String_Builder *sb, Register reg);
void sb_insert_addimm(String_Builder *sb, Register reg, int32_t v);
void sb_insert_add(String_Builder *sb, Register src, Register dst);

void sb_insert_dec(String_Builder *sb, Register reg);
void sb_insert_subimm(String_Builder *sb, Register reg, int32_t v);
void sb_insert_sub(String_Builder *sb, Register src, Register dst);

void sb_insert_2m(String_Builder *sb, Register reg);
void sb_insert_shlimm(String_Builder *sb, Register reg, uint8_t v);
void sb_insert_shl(String_Builder *sb, Register reg, Register v);
void sb_insert_salimm(String_Builder *sb, Register reg, uint8_t v);
void sb_insert_sal(String_Builder *sb, Register reg, Register v);
void sb_insert_imulimm(String_Builder *sb, Register reg, int32_t v);
void sb_insert_imul(String_Builder *sb, Register src, Register dst);

void sb_insert_2d(String_Builder *sb, Register reg);
void sb_insert_shrimm(String_Builder *sb, Register reg, uint8_t v);
void sb_insert_shr(String_Builder *sb, Register reg, Register v);
void sb_insert_sarimm(String_Builder *sb, Register reg, uint8_t v);
void sb_insert_sar(String_Builder *sb, Register reg, Register v);
void sb_insert_idivabs(String_Builder *sb, Register reg, int64_t v);
void sb_insert_idiv(String_Builder *sb, Register src, Register dst);

void sb_insert_cmpimm(String_Builder *sb, Register reg, int32_t v);
void sb_insert_cmp(String_Builder *sb, Register src, Register dst);

void sb_insert_pushimm(String_Builder *sb, int32_t v);
void sb_insert_push(String_Builder *sb, Register reg);
void sb_insert_pop(String_Builder *sb, Register reg);

void sb_insert_set_rspabs(String_Builder *sb, void *v);
void sb_insert_set_rsp(String_Builder *sb, Register reg);
void sb_insert_get_rsp(String_Builder *sb, Register reg);
void sb_insert_add_rspimm(String_Builder *sb, int32_t reg);
void sb_insert_add_rsp(String_Builder *sb, Register reg);
void sb_insert_sub_rspimm(String_Builder *sb, int32_t reg);
void sb_insert_sub_rsp(String_Builder *sb, Register reg);

void sb_insert_get_flagimm(String_Builder *sb, Register reg, int32_t v, COND_FLAGS flag);
void sb_insert_get_flag(String_Builder *sb, Register src, Register dst, COND_FLAGS flag);

void sb_insert_not(String_Builder *sb, Register reg);
void sb_insert_neg(String_Builder *sb, Register reg);
void sb_insert_andimm(String_Builder *sb, Register reg, int32_t v);
void sb_insert_and(String_Builder *sb, Register src, Register dst);
void sb_insert_orimm(String_Builder *sb, Register reg, int32_t v);
void sb_insert_or(String_Builder *sb, Register src, Register dst);
void sb_insert_xorimm(String_Builder *sb, Register reg, int32_t v);
void sb_insert_xor(String_Builder *sb, Register src, Register dst);

size_t sb_start_jmp(String_Builder *sb);
size_t sb_start_jcc(String_Builder *sb, COND_FLAGS flag);
void sb_end_jmp(String_Builder *sb, size_t start_handle);

size_t get_jmp_marker(String_Builder *sb);
void sb_insert_jmp(String_Builder *sb, size_t jmp_handle);
void sb_insert_jcc(String_Builder *sb, size_t jmp_handle, COND_FLAGS flag);

Register get_register(uint8_t n);
Register reg_make_ptr(Register reg, int32_t offset);

#endif