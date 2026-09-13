// SPDX-License-Identifier: 0BSD
#include "instructions.hpp"

const instruc_t Instructions[I_last] =
{
  { "", 0 },
  { "add", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "addc", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "and", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "asl", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "asl2", CF_USE1 | CF_CHG1 },
  { "asr", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "bcc", CF_USE1 | CF_JUMP },
  { "bclr", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "bcs", CF_USE1 | CF_JUMP },
  { "beq", CF_USE1 | CF_JUMP },
  { "bge", CF_USE1 | CF_JUMP },
  { "bgt", CF_USE1 | CF_JUMP },
  { "bhi", CF_USE1 | CF_JUMP },
  { "ble", CF_USE1 | CF_JUMP },
  { "bls", CF_USE1 | CF_JUMP },
  { "blt", CF_USE1 | CF_JUMP },
  { "bnc", CF_USE1 | CF_JUMP },
  { "bne", CF_USE1 | CF_JUMP },
  { "bns", CF_USE1 | CF_JUMP },
  { "bra", CF_USE1 | CF_STOP | CF_JUMP },
  { "break", CF_STOP },
  { "bset", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "btst", CF_USE1 | CF_USE2 },
  { "bvc", CF_USE1 | CF_JUMP },
  { "bvs", CF_USE1 | CF_JUMP },
  { "call", CF_USE1 | CF_USE2 | CF_USE3 | CF_CALL },
  { "calls", CF_USE1 | CF_CALL },
  { "clr", CF_USE1 | CF_CHG1 },
  { "cmp", CF_USE1 | CF_USE2 },
  { "div", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "divu", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "ext", CF_USE1 | CF_CHG1 },
  { "extb", CF_USE1 | CF_CHG1 },
  { "extbu", CF_USE1 | CF_CHG1 },
  { "exth", CF_USE1 | CF_CHG1 },
  { "exthu", CF_USE1 | CF_CHG1 },
  { "inc", CF_USE1 | CF_CHG1 },
  { "inc4", CF_USE1 | CF_CHG1 },
  { "jmp", CF_USE1 | CF_STOP | CF_JUMP },
  { "lcc", CF_JUMP },
  { "lcs", CF_JUMP },
  { "leq", CF_JUMP },
  { "lge", CF_JUMP },
  { "lgt", CF_JUMP },
  { "lhi", CF_JUMP },
  { "lle", CF_JUMP },
  { "lls", CF_JUMP },
  { "llt", CF_JUMP },
  { "lne", CF_JUMP },
  { "lra", CF_STOP | CF_JUMP },
  { "lsr", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "mov", CF_USE1 | CF_CHG2 },
  { "movbu", CF_USE1 | CF_CHG2 },
  { "movhu", CF_USE1 | CF_CHG2 },
  { "movm", CF_USE1 | CF_CHG2 },
  { "mul", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "mulu", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "nop", 0 },
  { "not", CF_USE1 | CF_CHG1 },
  { "or", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "ret", CF_USE1 | CF_USE2 | CF_STOP },
  { "retf", CF_USE1 | CF_USE2 | CF_STOP },
  { "rets", CF_USE1 | CF_USE2 | CF_STOP },
  { "rol", CF_USE1 | CF_CHG1 },
  { "ror", CF_USE1 | CF_CHG1 },
  { "rti", CF_USE1 | CF_USE2 | CF_STOP },
  { "rtm", CF_USE1 | CF_USE2 | CF_STOP },
  { "setlb", 0 },
  { "sub", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "subc", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "syscall", CF_USE1 | CF_STOP },
  { "trap", CF_STOP },
  { "udf00", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf01", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf02", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf03", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf04", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf05", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf06", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf07", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf08", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf09", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf10", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf11", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf12", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf13", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf14", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf15", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udf20", CF_USE1 | CF_USE2 },
  { "udf21", CF_USE1 | CF_USE2 },
  { "udf22", CF_USE1 | CF_USE2 },
  { "udf23", CF_USE1 | CF_USE2 },
  { "udf24", CF_USE1 | CF_USE2 },
  { "udf25", CF_USE1 | CF_USE2 },
  { "udf26", CF_USE1 | CF_USE2 },
  { "udf27", CF_USE1 | CF_USE2 },
  { "udf28", CF_USE1 | CF_USE2 },
  { "udf29", CF_USE1 | CF_USE2 },
  { "udf30", CF_USE1 | CF_USE2 },
  { "udf31", CF_USE1 | CF_USE2 },
  { "udf32", CF_USE1 | CF_USE2 },
  { "udf33", CF_USE1 | CF_USE2 },
  { "udf34", CF_USE1 | CF_USE2 },
  { "udf35", CF_USE1 | CF_USE2 },
  { "udfu00", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udfu01", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udfu02", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udfu03", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udfu04", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udfu05", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udfu06", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udfu07", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udfu08", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udfu09", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udfu10", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udfu11", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udfu12", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udfu13", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udfu14", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "udfu15", CF_USE1 | CF_USE2 | CF_CHG2 },
  { "xor", CF_USE1 | CF_USE2 | CF_CHG2 },
};

static_assert(qnumber(Instructions) == I_last, "Instruction table mismatch");

const char *instruction_description(uint16 itype)
{
  switch ( itype )
  {
    case I_add: return "Add";
    case I_addc: return "Add with carry";
    case I_and: return "Bitwise AND";
    case I_asl: return "Arithmetic shift left";
    case I_asl2: return "Arithmetic shift left by two";
    case I_asr: return "Arithmetic shift right";
    case I_bcc: return "Conditional operation: BCC";
    case I_bclr: return "Clear bits in memory";
    case I_bcs: return "Conditional operation: BCS";
    case I_beq: return "Conditional operation: BEQ";
    case I_bge: return "Conditional operation: BGE";
    case I_bgt: return "Conditional operation: BGT";
    case I_bhi: return "Conditional operation: BHI";
    case I_ble: return "Conditional operation: BLE";
    case I_bls: return "Conditional operation: BLS";
    case I_blt: return "Conditional operation: BLT";
    case I_bnc: return "Conditional operation: BNC";
    case I_bne: return "Conditional operation: BNE";
    case I_bns: return "Conditional operation: BNS";
    case I_bra: return "Branch always";
    case I_break: return "Debugger break";
    case I_bset: return "Set bits in memory";
    case I_btst: return "Test bits";
    case I_bvc: return "Conditional operation: BVC";
    case I_bvs: return "Conditional operation: BVS";
    case I_call: return "Call with register save list";
    case I_calls: return "Compact subroutine call";
    case I_clr: return "Clear";
    case I_cmp: return "Compare";
    case I_div: return "Signed divide";
    case I_divu: return "Unsigned divide";
    case I_ext: return "Extend value";
    case I_extb: return "Sign-extend byte";
    case I_extbu: return "Zero-extend byte";
    case I_exth: return "Sign-extend halfword";
    case I_exthu: return "Zero-extend halfword";
    case I_inc: return "Increment";
    case I_inc4: return "Increment by four";
    case I_jmp: return "Unconditional jump";
    case I_lcc: return "Conditional operation: LCC";
    case I_lcs: return "Conditional operation: LCS";
    case I_leq: return "Conditional operation: LEQ";
    case I_lge: return "Conditional operation: LGE";
    case I_lgt: return "Conditional operation: LGT";
    case I_lhi: return "Conditional operation: LHI";
    case I_lle: return "Conditional operation: LLE";
    case I_lls: return "Conditional operation: LLS";
    case I_llt: return "Conditional operation: LLT";
    case I_lne: return "Conditional operation: LNE";
    case I_lra: return "Conditional operation: LRA";
    case I_lsr: return "Logical shift right";
    case I_mov: return "Move value";
    case I_movbu: return "Move byte with zero extension";
    case I_movhu: return "Move halfword with zero extension";
    case I_movm: return "Move multiple registers";
    case I_mul: return "Signed multiply";
    case I_mulu: return "Unsigned multiply";
    case I_nop: return "No operation";
    case I_not: return "Bitwise complement";
    case I_or: return "Bitwise OR";
    case I_ret: return "Return and restore registers";
    case I_retf: return "Return through MDR";
    case I_rets: return "Return from compact call";
    case I_rol: return "Rotate left through carry";
    case I_ror: return "Rotate right through carry";
    case I_rti: return "Return from interrupt";
    case I_rtm: return "RTM instruction";
    case I_setlb: return "SETLB instruction";
    case I_sub: return "Subtract";
    case I_subc: return "Subtract with borrow";
    case I_syscall: return "System call";
    case I_trap: return "Software trap";
    case I_udf00: return "User-defined instruction";
    case I_udf01: return "User-defined instruction";
    case I_udf02: return "User-defined instruction";
    case I_udf03: return "User-defined instruction";
    case I_udf04: return "User-defined instruction";
    case I_udf05: return "User-defined instruction";
    case I_udf06: return "User-defined instruction";
    case I_udf07: return "User-defined instruction";
    case I_udf08: return "User-defined instruction";
    case I_udf09: return "User-defined instruction";
    case I_udf10: return "User-defined instruction";
    case I_udf11: return "User-defined instruction";
    case I_udf12: return "User-defined instruction";
    case I_udf13: return "User-defined instruction";
    case I_udf14: return "User-defined instruction";
    case I_udf15: return "User-defined instruction";
    case I_udf20: return "User-defined instruction";
    case I_udf21: return "User-defined instruction";
    case I_udf22: return "User-defined instruction";
    case I_udf23: return "User-defined instruction";
    case I_udf24: return "User-defined instruction";
    case I_udf25: return "User-defined instruction";
    case I_udf26: return "User-defined instruction";
    case I_udf27: return "User-defined instruction";
    case I_udf28: return "User-defined instruction";
    case I_udf29: return "User-defined instruction";
    case I_udf30: return "User-defined instruction";
    case I_udf31: return "User-defined instruction";
    case I_udf32: return "User-defined instruction";
    case I_udf33: return "User-defined instruction";
    case I_udf34: return "User-defined instruction";
    case I_udf35: return "User-defined instruction";
    case I_udfu00: return "User-defined instruction";
    case I_udfu01: return "User-defined instruction";
    case I_udfu02: return "User-defined instruction";
    case I_udfu03: return "User-defined instruction";
    case I_udfu04: return "User-defined instruction";
    case I_udfu05: return "User-defined instruction";
    case I_udfu06: return "User-defined instruction";
    case I_udfu07: return "User-defined instruction";
    case I_udfu08: return "User-defined instruction";
    case I_udfu09: return "User-defined instruction";
    case I_udfu10: return "User-defined instruction";
    case I_udfu11: return "User-defined instruction";
    case I_udfu12: return "User-defined instruction";
    case I_udfu13: return "User-defined instruction";
    case I_udfu14: return "User-defined instruction";
    case I_udfu15: return "User-defined instruction";
    case I_xor: return "Bitwise exclusive OR";
    default: return nullptr;
  }
}
