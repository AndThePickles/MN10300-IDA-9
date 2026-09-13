// SPDX-License-Identifier: 0BSD
#include "mn103.hpp"

namespace
{
class mn103_outctx_t : public outctx_t
{
  mn103_outctx_t() = delete;

  static uint32 numeric_sign_flags(const op_t &op)
  {
    return (op.specflag1 & MN103_NUMERIC_SIGNED) != 0
         ? OOF_SIGNED
         : OOFS_NOSIGN;
  }

  void out_register_id(int reg)
  {
    out_register(ph.reg_names[reg]);
  }

  void out_address(const op_t &op)
  {
    const ea_t target = map_code_ea(insn, op);
    if ( !out_name_expr(op, target, op.addr) )
    {
      out_value(op, OOF_ADDR | OOF_NUMBER | OOFS_NOSIGN | OOFW_32);
      remember_problem(PR_NONAME, insn.ea);
    }
  }

  void out_reglist(uval_t value)
  {
    struct item_t { uint8 mask; int reg; const char *fallback; };
    static const item_t items[] =
    {
      { 0x80, rD2, nullptr }, { 0x40, rD3, nullptr },
      { 0x20, rA2, nullptr }, { 0x10, rA3, nullptr },
      { 0x08, -1, "other" }, { 0x04, -1, "exreg0" },
      { 0x02, -1, "exreg1" }, { 0x01, -1, "exother" },
    };
    bool comma = false;
    out_symbol('[');
    for ( const item_t &item : items )
    {
      if ( (value & item.mask) == 0 )
        continue;
      if ( comma )
        out_symbol(',');
      if ( item.reg >= 0 )
        out_register_id(item.reg);
      else
        out_register(item.fallback);
      comma = true;
    }
    out_symbol(']');
  }

public:
  bool out_operand(const op_t &op)
  {
    switch ( op.type )
    {
      case o_void:
        return false;
      case o_reg:
        out_register_id(op.reg);
        break;
      case o_imm:
        out_value(op, numeric_sign_flags(op) | OOFW_IMM);
        break;
      case o_near:
        out_address(op);
        break;
      case o_mem:
        out_symbol('(');
        out_address(op);
        out_symbol(')');
        break;
      case o_displ:
        out_symbol('(');
        out_value(op, OOF_ADDR | numeric_sign_flags(op) | OOFW_32);
        out_symbol(',');
        out_register_id(op.reg);
        out_symbol(')');
        break;
      case o_phrase:
        out_symbol('(');
        if ( op.specflag2 == PHRASE_HAS_INDEX )
        {
          out_register_id(op.specflag1);
          out_symbol(',');
        }
        out_register_id(op.phrase);
        out_symbol(')');
        break;
      case o_reglist:
        out_reglist(op.value);
        break;
      default:
        return false;
    }
    return true;
  }

  void out_insn()
  {
    out_mnemonic();
    bool first = true;
    for ( int i = 0; i < UA_MAXOP && insn.ops[i].type != o_void; ++i )
    {
      if ( !first )
      {
        out_symbol(',');
        out_char(' ');
      }
      out_one_operand(i);
      first = false;
    }
    out_immchar_cmts();
    flush_outbuf();
  }
};

CASSERT(sizeof(mn103_outctx_t) == sizeof(outctx_t));
}

void idaapi mn103_out_insn(outctx_t &ctx)
{
  static_cast<mn103_outctx_t &>(ctx).out_insn();
}

bool idaapi mn103_out_operand(outctx_t &ctx, const op_t &op)
{
  return static_cast<mn103_outctx_t &>(ctx).out_operand(op);
}

void mn103_t::out_header(outctx_t &ctx) const
{
  ctx.gen_header(GH_PRINT_ALL_BUT_BYTESEX);
}

void mn103_t::out_segment_start(outctx_t &ctx, const segment_t &seg) const
{
  qstring name;
  get_visible_segm_name(&name, &seg);
  ctx.gen_printf(DEFAULT_INDENT, COLSTR(".section %s", SCOLOR_ASMDIR), name.c_str());
  if ( (inf_get_outflags() & OFLG_GEN_ORG) != 0 )
  {
    const ea_t org = ctx.insn_ea - get_segm_base(&seg);
    if ( org != 0 )
    {
      char value[MAX_NUMBUF];
      btoa(value, sizeof(value), org);
      ctx.gen_cmt_line("%s %s", ash.origin, value);
    }
  }
}

void mn103_t::out_footer(outctx_t &ctx) const
{
  if ( ash.end == nullptr )
  {
    ctx.gen_cmt_line("end of file");
    return;
  }
  ctx.gen_empty_line();
  ctx.out_line(ash.end, COLOR_ASMDIR);
  ctx.flush_outbuf(DEFAULT_INDENT);
}
