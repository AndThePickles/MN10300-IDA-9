// SPDX-License-Identifier: 0BSD
#include "decoder.hpp"

#include <algorithm>

namespace mn103
{
namespace
{
constexpr operand_desc_t operands[] =
{
  { 0,  0, OF_NONE },                                      // none
  { 2,  0, OF_DREG }, { 2,  2, OF_DREG }, { 2,  4, OF_DREG },
  { 2,  2, OF_DREG }, { 2,  4, OF_DREG },
  { 2,  0, OF_AREG }, { 2,  2, OF_AREG }, { 2,  4, OF_AREG },
  { 2,  0, OF_AREG }, { 2,  2, OF_AREG }, { 2,  4, OF_AREG },
  { 8,  0, OF_NONE },                                      // imm8
  { 16, 0, OF_NONE },                                      // imm16
  { 16, 0, OF_SIGNED | OF_PCREL },                         // imm16_pcrel
  { 16, 0, OF_MEMADDR },                                   // imm16_mem
  { 16, 0, OF_SPLIT },                                     // imm32
  { 16, 0, OF_SPLIT | OF_PCREL },                          // imm32_pcrel
  { 16, 0, OF_SPLIT | OF_MEMADDR },                        // imm32_mem
  { 16, 8, OF_SPLIT | OF_MEMADDR },                        // imm32_lowshift8
  { 24, 0, OF_SPLIT | OF_PCREL },                          // imm32_high24
  { 24,16, OF_SPLIT | OF_PCREL },                          // imm32_high24_lowshift16
  { 0,  0, OF_SP }, { 0, 0, OF_PSW }, { 0, 0, OF_MDR },
  { 2,  2, OF_DREG },                                      // di
  { 8,  0, OF_SIGNED }, { 16, 0, OF_SIGNED },
  { 8,  0, OF_SIGNED | OF_PCREL },
  { 8,  8, OF_SIGNED },
  { 8,  0, OF_SIGNED }, { 16, 0, OF_SIGNED },
  { 0,  0, OF_PAREN },
  { 2,  0, OF_DREG | OF_REPEATED },
  { 2,  0, OF_AREG | OF_REPEATED },
  { 16, 8, OF_SIGNED | OF_PCREL },
  { 8,  0, OF_EXTENDED },
  { 8,  8, OF_EXTENDED | OF_REGLIST },
  { 8,  8, OF_REGLIST },
  { 8,  0, OF_REGLIST },
};

static_assert(qnumber(operands) == size_t(operand_code_t::regs) + 1,
              "Operand descriptor table mismatch");

struct decoded_token_t
{
  operand_code_t code = operand_code_t::none;
  uint32_t value = 0;
  int32_t signed_value = 0;
  uint16_t flags = OF_NONE;
};

uint32_t byte_mask(unsigned bits)
{
  return bits >= 32 ? 0xFFFFFFFFu : ((uint32_t(1) << bits) - 1u);
}

int32_t sign_extend(uint32_t value, unsigned bits)
{
  if ( bits == 0 || bits >= 32 )
    return int32_t(value);
  const uint32_t sign = uint32_t(1) << (bits - 1);
  return int32_t((value ^ sign) - sign);
}

unsigned extra_shift(format_t format)
{
  switch ( format )
  {
    case format_t::s1:
    case format_t::d1:
      return 8;
    case format_t::s2:
    case format_t::s4:
    case format_t::d2:
    case format_t::d4:
    case format_t::d5:
      return 16;
    default:
      return 0;
  }
}

void canonical_fields(
        const opcode_rule_t &rule,
        const uint8_t bytes[7],
        uint32_t *word,
        uint32_t *extension)
{
  *extension = 0;
  switch ( rule.format )
  {
    case format_t::s0:
      *word = bytes[0];
      break;
    case format_t::s1:
    case format_t::d0:
      *word = (uint32_t(bytes[0]) << 8) | bytes[1];
      break;
    case format_t::d1:
      *word = (uint32_t(bytes[0]) << 16) | (uint32_t(bytes[1]) << 8) | bytes[2];
      break;
    case format_t::s2:
      // Most S2 encodings contain a little-endian 16-bit trailing field.
      // RET/RETF are architectural exceptions: byte 1 is an 8-bit register
      // mask and byte 2 is an independent unsigned 8-bit stack size.
      if ( rule.itype == I_ret || rule.itype == I_retf )
        *word = (uint32_t(bytes[0]) << 16) | (uint32_t(bytes[1]) << 8) | bytes[2];
      else
        *word = (uint32_t(bytes[0]) << 16) | (uint32_t(bytes[2]) << 8) | bytes[1];
      break;
    case format_t::d2:
      // Indexed bit operations have two independent byte fields.
      if ( rule.itype == I_bset || rule.itype == I_bclr || rule.itype == I_btst )
        *word = (uint32_t(bytes[0]) << 24) | (uint32_t(bytes[1]) << 16)
              | (uint32_t(bytes[2]) << 8) | bytes[3];
      else
        *word = (uint32_t(bytes[0]) << 24) | (uint32_t(bytes[1]) << 16)
              | (uint32_t(bytes[3]) << 8) | bytes[2];
      break;
    case format_t::d3:
      // Absolute 16-bit bit operations: little-endian address, then imm8.
      *word = (uint32_t(bytes[0]) << 24) | (uint32_t(bytes[1]) << 16)
            | (uint32_t(bytes[3]) << 8) | bytes[2];
      *extension = bytes[4];
      break;
    case format_t::s4:
      if ( bytes[0] == 0xDC )
      {
        *word = (uint32_t(bytes[0]) << 24) | (uint32_t(bytes[4]) << 16)
              | (uint32_t(bytes[3]) << 8) | bytes[2];
        *extension = bytes[1];
      }
      else
      {
        *word = (uint32_t(bytes[0]) << 24) | (uint32_t(bytes[2]) << 16)
              | (uint32_t(bytes[1]) << 8) | bytes[3];
        *extension = bytes[4];
      }
      break;
    case format_t::d4:
      *word = (uint32_t(bytes[0]) << 24) | (uint32_t(bytes[1]) << 16)
            | (uint32_t(bytes[5]) << 8) | bytes[4];
      *extension = (uint32_t(bytes[3]) << 8) | bytes[2];
      break;
    case format_t::d5:
      *word = (uint32_t(bytes[0]) << 24) | (uint32_t(bytes[1]) << 16)
            | (uint32_t(bytes[5]) << 8) | bytes[4];
      *extension = (uint32_t(bytes[3]) << 16) | (uint32_t(bytes[2]) << 8) | bytes[6];
      break;
    case format_t::s6:
      *word = (uint32_t(bytes[0]) << 24) | (uint32_t(bytes[4]) << 16)
            | (uint32_t(bytes[3]) << 8) | bytes[2];
      *extension = (uint32_t(bytes[1]) << 16) | (uint32_t(bytes[5]) << 8) | bytes[6];
      break;
  }
}

decoded_token_t decode_token(
        operand_code_t code,
        format_t format,
        uint32_t word,
        uint32_t extension)
{
  const operand_desc_t &desc = operand_desc(code);
  decoded_token_t result;
  result.code = code;
  result.flags = desc.flags;

  if ( (desc.flags & (OF_PAREN | OF_SP | OF_PSW | OF_MDR)) != 0 )
    return result;

  uint32_t value;
  if ( (desc.flags & OF_SPLIT) != 0 )
  {
    const unsigned lower_bits = 32u - desc.bits;
    value = (word & byte_mask(desc.bits)) << lower_bits;
    value |= (extension >> desc.shift) & byte_mask(lower_bits);
  }
  else if ( (desc.flags & OF_EXTENDED) != 0 )
  {
    value = (extension >> desc.shift) & byte_mask(desc.bits);
  }
  else
  {
    unsigned shift = desc.shift;
    if ( (desc.flags & (OF_DREG | OF_AREG)) != 0 )
      shift += extra_shift(format);
    value = (word >> shift) & byte_mask(desc.bits);
  }

  result.value = value;
  result.signed_value = (desc.flags & OF_SIGNED) != 0
                      ? sign_extend(value, desc.bits)
                      : int32_t(value);
  return result;
}

int register_from_token(const decoded_token_t &token)
{
  if ( (token.flags & OF_DREG) != 0 )
    return rD0 + int(token.value & 3);
  if ( (token.flags & OF_AREG) != 0 )
    return rA0 + int(token.value & 3);
  if ( (token.flags & OF_SP) != 0 )
    return rSP;
  if ( (token.flags & OF_PSW) != 0 )
    return rPSW;
  if ( (token.flags & OF_MDR) != 0 )
    return rMDR;
  return -1;
}

void set_dtype(op_t &op, unsigned bits)
{
  op.dtype = bits <= 8 ? dt_byte : bits <= 16 ? dt_word : dt_dword;
}

void make_simple_operand(op_t &op, const decoded_token_t &token, ea_t ea)
{
  const int reg = register_from_token(token);
  if ( reg >= 0 )
  {
    op.type = o_reg;
    op.reg = uint16(reg);
    op.dtype = dt_dword;
  }
  else if ( (token.flags & OF_REGLIST) != 0 )
  {
    op.type = o_reglist;
    op.value = token.value;
    op.dtype = dt_dword;
  }
  else if ( (token.flags & OF_PCREL) != 0 )
  {
    op.type = o_near;
    op.addr = uint32_t(uint32_t(ea) + uint32_t(token.signed_value));
    op.dtype = dt_code;
  }
  else
  {
    op.type = o_imm;
    if ( (token.flags & OF_SIGNED) != 0 )
      op.specflag1 |= MN103_NUMERIC_SIGNED;
    op.value = (token.flags & OF_SIGNED) != 0
             ? uval_t(sval_t(token.signed_value))
             : token.value;
    set_dtype(op, operand_desc(token.code).bits);
  }
}

void make_memory_operand(
        op_t &op,
        const decoded_token_t *items,
        size_t count,
        uint16_t itype)
{
  const decoded_token_t *number = nullptr;
  int regs[2] = { -1, -1 };
  size_t reg_count = 0;
  for ( size_t i = 0; i < count; ++i )
  {
    int reg = register_from_token(items[i]);
    if ( reg >= 0 && reg_count < qnumber(regs) )
      regs[reg_count++] = reg;
    else if ( reg < 0 )
      number = &items[i];
  }

  if ( reg_count == 0 && number != nullptr )
  {
    op.type = o_mem;
    op.addr = number->value;
  }
  else if ( reg_count == 1 && number == nullptr )
  {
    op.type = o_phrase;
    op.phrase = uint16(regs[0]);
  }
  else if ( reg_count == 1 && number != nullptr )
  {
    op.type = o_displ;
    op.reg = uint16(regs[0]);
    if ( (number->flags & OF_SIGNED) != 0 )
      op.specflag1 |= MN103_NUMERIC_SIGNED;
    op.addr = (number->flags & OF_SIGNED) != 0
            ? ea_t(sval_t(number->signed_value))
            : number->value;
  }
  else if ( reg_count == 2 )
  {
    op.type = o_phrase;
    op.phrase = uint16(regs[1]);
    op.specflag1 = uint8(regs[0]);
    op.specflag2 = PHRASE_HAS_INDEX;
  }

  op.dtype = itype == I_movbu || itype == I_bset || itype == I_bclr || itype == I_btst
           ? dt_byte
           : itype == I_movhu ? dt_word : dt_dword;
}

bool materialize_operands(
        insn_t &insn,
        const opcode_rule_t &rule,
        uint32_t word,
        uint32_t extension)
{
  decoded_token_t tokens[8];
  for ( size_t i = 0; i < rule.operand_count; ++i )
    tokens[i] = decode_token(rule.operands[i], rule.format, word, extension);

  size_t source = 0;
  size_t destination = 0;
  while ( source < rule.operand_count && destination < UA_MAXOP )
  {
    op_t &op = insn.ops[destination];
    op.n = uint8(destination);
    op.offb = 0;
    op.specflag1 = 0;
    op.specflag2 = 0;
    if ( (tokens[source].flags & OF_PAREN) != 0 )
    {
      const size_t first = ++source;
      while ( source < rule.operand_count && (tokens[source].flags & OF_PAREN) == 0 )
        ++source;
      if ( source >= rule.operand_count )
        return false;
      make_memory_operand(op, &tokens[first], source - first, rule.itype);
      ++source;
    }
    else
    {
      make_simple_operand(op, tokens[source], insn.ea);
      ++source;
    }
    ++destination;
  }
  return source == rule.operand_count;
}
}

const operand_desc_t &operand_desc(operand_code_t code)
{
  return operands[size_t(code)];
}

uint8_t instruction_size(uint8_t b, uint8_t second_byte)
{
  const unsigned hi = b & 0xF0;
  const bool unequal_regs = ((b >> 2) & 3) != (b & 3);
  if ( (b & 0xF3) == 0x00 || hi == 0x10 || (b & 0xFC) == 0x3C
    || (b & 0xF3) == 0x41 || (b & 0xF3) == 0x40
    || (b & 0xFC) == 0x50 || (b & 0xFC) == 0x54
    || hi == 0x60 || hi == 0x70
    || ((hi == 0x80 || hi == 0x90 || hi == 0xA0 || hi == 0xB0) && unequal_regs)
    || b == 0xCB || (b & 0xFC) == 0xD0 || (b & 0xFC) == 0xD4
    || (b & 0xFC) == 0xD8 || hi == 0xE0 || b == 0xFF )
    return 1;

  if ( hi == 0x80 || hi == 0x90 || hi == 0xA0 || hi == 0xB0
    || (b & 0xFC) == 0x20 || (b & 0xFC) == 0x28
    || (b & 0xF3) == 0x43 || (b & 0xF3) == 0x42
    || (b & 0xFC) == 0x58 || (b & 0xFC) == 0x5C
    || (hi == 0xC0 && b != 0xCB && b != 0xCC && b != 0xCD)
    || (b >= 0xF0 && b <= 0xF6) )
    return 2;

  if ( b == 0xF8 || b == 0xCC || b == 0xF9
    || (b & 0xF3) == 0x01 || (b & 0xF3) == 0x02 || (b & 0xF3) == 0x03
    || (b & 0xFC) == 0x24 || (b & 0xFC) == 0x2C
    || (b & 0xFC) == 0x30 || (b & 0xFC) == 0x34 || (b & 0xFC) == 0x38
    || b == 0xDE || b == 0xDF )
    return 3;

  if ( b == 0xFA || b == 0xF7 || b == 0xFB )
    return 4;
  if ( b == 0xCD || b == 0xDC )
    return 5;
  if ( b == 0xFD || b == 0xFC )
    return 6;
  if ( b == 0xDD )
    return 7;
  if ( b == 0xFE )
    return (second_byte & 0xF8) == 0x80 ? 5 : 7;
  return 0;
}

bool decode(insn_t &insn)
{
  uint8_t bytes[7] = {};
  if ( !is_loaded(insn.ea) )
    return false;
  bytes[0] = get_byte(insn.ea);
  if ( bytes[0] == 0xFE )
  {
    if ( !is_loaded(insn.ea + 1) )
      return false;
    bytes[1] = get_byte(insn.ea + 1);
  }
  uint8_t size = instruction_size(bytes[0], bytes[1]);
  if ( size == 0 )
    return false;
  for ( uint8_t i = 1; i < size; ++i )
  {
    if ( !is_loaded(insn.ea + i) )
      return false;
    bytes[i] = get_byte(insn.ea + i);
  }

  uint32_t packed = 0;
  for ( uint8_t i = 0; i < std::min<uint8_t>(size, 4); ++i )
    packed = (packed << 8) | bytes[i];

  for ( size_t i = 0; i < opcode_rule_count; ++i )
  {
    const opcode_rule_t &rule = opcode_rules[i];
    if ( rule.size != size || (packed & rule.mask) != rule.opcode )
      continue;

    uint32_t word = 0;
    uint32_t extension = 0;
    canonical_fields(rule, bytes, &word, &extension);
    insn.itype = rule.itype;
    insn.size = size;
    for ( op_t &op : insn.ops )
      op.type = o_void;
    return materialize_operands(insn, rule, word, extension);
  }
  return false;
}
}

int idaapi mn103_ana(insn_t *insn)
{
  return mn103::decode(*insn) ? insn->size : 0;
}
