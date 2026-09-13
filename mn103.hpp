// SPDX-License-Identifier: 0BSD
#pragma once

#include <ida.hpp>
#include <idp.hpp>
#include <ua.hpp>
#include <bytes.hpp>
#include <auto.hpp>
#include <name.hpp>
#include <offset.hpp>
#include <segment.hpp>
#include <kernwin.hpp>
#include <problems.hpp>
#include <lines.hpp>
#include <loader.hpp>
#include <iohandler.hpp>

#include "instructions.hpp"

idaman processor_t ida_module_data LPH;

#define PROCMOD_NAME mn103
#define PROCMOD_NODE_NAME "$ mn103.0bsd"

enum register_id_t : uint8
{
  rA0, rA1, rA2, rA3,
  rD0, rD1, rD2, rD3,
  rMDR, rPSW, rSP, rLIR, rLAR,
  rVcs, rVds,
};

// Custom operand containing the 8-bit MOVM/CALL register-list mask.
constexpr optype_t o_reglist = o_idpspec0;

// o_phrase: nonzero when specflag1 contains a second register that is printed
// before phrase. This represents (Di,An).
constexpr uint8 PHRASE_HAS_INDEX = 0x01;

// For numeric operands, remember whether the architecture describes the
// encoded field as signed. o_phrase uses specflag1 for its index register,
// but numeric operand types do not share that representation.
constexpr uint8 MN103_NUMERIC_SIGNED = 0x01;

struct mn103_t : public procmod_t
{
  netnode helper;
  iohandler_t ioh = iohandler_t(helper);
  bool flow = false;

  virtual ssize_t idaapi on_event(ssize_t msgid, va_list va) override;

  int emu(const insn_t &insn);
  void handle_operand(const insn_t &insn, const op_t &op, bool is_load);
  void out_header(outctx_t &ctx) const;
  void out_footer(outctx_t &ctx) const;
  void out_segment_start(outctx_t &ctx, const segment_t &seg) const;
  void load_from_idb();
};

extern int data_id;

int idaapi mn103_ana(insn_t *insn);
void idaapi mn103_out_insn(outctx_t &ctx);
bool idaapi mn103_out_operand(outctx_t &ctx, const op_t &op);
