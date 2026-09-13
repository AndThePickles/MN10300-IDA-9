// SPDX-License-Identifier: 0BSD
#include "mn103.hpp"

void mn103_t::handle_operand(const insn_t &insn, const op_t &op, bool is_load)
{
  switch ( op.type )
  {
    case o_void:
    case o_reg:
    case o_phrase:
    case o_reglist:
      break;

    case o_imm:
      if ( is_load )
      {
        set_immd(insn.ea);
        const flags64_t flags = get_flags(insn.ea);
        if ( op_adds_xrefs(flags, op.n) )
        {
          const uint32 sign = (op.specflag1 & MN103_NUMERIC_SIGNED) != 0
                            ? OOF_SIGNED : OOFS_NOSIGN;
          insn.add_off_drefs(op, dr_O, sign);
        }
      }
      break;

    case o_displ:
      if ( is_off(get_flags(insn.ea), op.n) )
      {
        const uint32 sign = (op.specflag1 & MN103_NUMERIC_SIGNED) != 0
                          ? OOF_SIGNED : OOFS_NOSIGN;
        insn.add_off_drefs(op, is_load ? dr_R : dr_W, sign | OOF_ADDR);
      }
      break;

    case o_mem:
      {
        const ea_t target = map_code_ea(insn, op);
        insn.create_op_data(target, op);
        insn.add_dref(target, op.offb, is_load ? dr_R : dr_W);
      }
      break;

    case o_near:
      {
        const ea_t target = map_code_ea(insn, op);
        const bool call = has_insn_feature(insn.itype, CF_CALL);
        insn.add_cref(target, op.offb, call ? fl_CN : fl_JN);
        if ( call )
          flow = func_does_return(target);
      }
      break;

    default:
      break;
  }
}

int mn103_t::emu(const insn_t &insn)
{
  const uint32 feature = insn.get_canon_feature(ph);
  flow = (feature & CF_STOP) == 0;

  static constexpr uint32 use_bits[UA_MAXOP] =
  {
    CF_USE1, CF_USE2, CF_USE3, CF_USE4,
    CF_USE5, CF_USE6, CF_USE7, CF_USE8,
  };
  static constexpr uint32 change_bits[UA_MAXOP] =
  {
    CF_CHG1, CF_CHG2, CF_CHG3, CF_CHG4,
    CF_CHG5, CF_CHG6, CF_CHG7, CF_CHG8,
  };

  for ( int i = 0; i < UA_MAXOP; ++i )
  {
    if ( (feature & use_bits[i]) != 0 )
      handle_operand(insn, insn.ops[i], true);
    if ( (feature & change_bits[i]) != 0 )
      handle_operand(insn, insn.ops[i], false);
  }

  if ( (feature & CF_JUMP) != 0 )
    remember_problem(PR_JUMP, insn.ea);
  if ( flow )
    add_cref(insn.ea, insn.ea + insn.size, fl_F);
  return 1;
}
