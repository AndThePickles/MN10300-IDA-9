// SPDX-License-Identifier: 0BSD
#pragma once

#include <array>
#include <cstdint>
#include "mn103.hpp"

namespace mn103
{
enum class format_t : uint8_t
{
  s0, s1, s2, s4, s6,
  d0, d1, d2, d3, d4, d5,
};

enum operand_flag_t : uint16_t
{
  OF_NONE     = 0,
  OF_DREG     = 1u << 0,
  OF_AREG     = 1u << 1,
  OF_SIGNED   = 1u << 2,
  OF_PAREN    = 1u << 3,
  OF_REPEATED = 1u << 4,
  OF_EXTENDED = 1u << 5,
  OF_SPLIT    = 1u << 6,
  OF_REGLIST  = 1u << 7,
  OF_PCREL    = 1u << 8,
  OF_MEMADDR  = 1u << 9,
  OF_SP       = 1u << 10,
  OF_PSW      = 1u << 11,
  OF_MDR      = 1u << 12,
};

enum class operand_code_t : uint8_t
{
  none,
  dn0, dn1, dn2, dm1, dm2,
  an0, an1, an2, am0, am1, am2,
  imm8, imm16, imm16_pcrel, imm16_mem,
  imm32, imm32_pcrel, imm32_mem, imm32_lowshift8,
  imm32_high24, imm32_high24_lowshift16,
  sp, psw, mdr, di,
  sd8, sd16, sd8n_pcrel, sd8n_shift8,
  simm8, simm16,
  paren, dn01, an01, d16_shift, imm8e,
  regse_shift8, regs_shift8, regs,
};

struct operand_desc_t
{
  uint8_t bits;
  int8_t shift;
  uint16_t flags;
};

struct opcode_rule_t
{
  uint16_t itype;
  uint32_t opcode;
  uint32_t mask;
  format_t format;
  uint8_t size;
  uint8_t operand_count;
  std::array<operand_code_t, 8> operands;
};

extern const opcode_rule_t opcode_rules[];
extern const size_t opcode_rule_count;

const operand_desc_t &operand_desc(operand_code_t code);
uint8_t instruction_size(uint8_t first_byte, uint8_t second_byte = 0);
bool decode(insn_t &insn);
}
