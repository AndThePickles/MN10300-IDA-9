// SPDX-License-Identifier: 0BSD
#include "mn103.hpp"
#include "version.hpp"

int data_id;

namespace
{
static const char *const register_names[] =
{
  "a0", "a1", "a2", "a3",
  "d0", "d1", "d2", "d3",
  "mdr", "psw", "sp", "lir", "lar",
  "cs", "ds",
};

static const uchar ret_rets[] = { 0xF0, 0xFC };
static const uchar ret_rti[]  = { 0xF0, 0xFD };
static const uchar ret_retf[] = { 0xDE };
static const uchar ret_ret[]  = { 0xDF };
static const bytes_t return_codes[] =
{
  { sizeof(ret_rets), ret_rets },
  { sizeof(ret_rti), ret_rti },
  { sizeof(ret_retf), ret_retf },
  { sizeof(ret_ret), ret_ret },
  { 0, nullptr },
};

static const char *const assembler_headers[] = { ".code", nullptr };

static const asm_t mn103_assembler =
{
  AS_COLON | ASH_HEXF3 | ASD_DECF0 | ASB_BINF2,
  0,
  "Generic MN10300 assembler",
  0,
  assembler_headers,
  ".org",
  ".end",
  ";",
  '"',
  '\'',
  "\\\"'",
  ".byte",
  ".byte",
  ".word",
  ".long",
  nullptr,
  nullptr,
  nullptr,
  nullptr,
  nullptr,
  nullptr,
  nullptr,
  ".space %s",
  ".equ",
  nullptr,
  ".",
  nullptr,
  nullptr,
  ".global",
  ".weak",
  ".extern",
  nullptr,
  nullptr,
  ".align",
  '(', ')',
  nullptr,
  "&",
  "|",
  "^",
  "~",
  "<<",
  ">>",
  nullptr,
  0,
  nullptr,
  nullptr,
  nullptr,
  nullptr,
  nullptr,
  nullptr,
  nullptr,
  nullptr,
  nullptr,
  nullptr,
};

static const asm_t *const assemblers[] = { &mn103_assembler, nullptr };
static const char *const short_names[] = { "mn103", nullptr };
static const char *const long_names[] = { "Panasonic/Matshita MN10300", nullptr };

static ssize_t idaapi notify(void *, int msgid, va_list)
{
  if ( msgid == processor_t::ev_get_procmod )
    return size_t(SET_MODULE_DATA(mn103_t));
  return 0;
}
}

void mn103_t::load_from_idb()
{
  ioh.restore_device();
}

ssize_t idaapi mn103_t::on_event(ssize_t msgid, va_list va)
{
  switch ( msgid )
  {
    case processor_t::ev_init:
      inf_set_be(false);
      helper.create(PROCMOD_NODE_NAME);
      msg("MN10300 processor module %s loaded\n", build_ver);
#ifdef _DEBUG
      msg("MN10300 processor module debug diagnostics enabled\n");
#endif
      break;

    case processor_t::ev_term:
      ioh.ports.clear();
      clr_module_data(data_id);
      break;

    case processor_t::ev_newfile:
      {
        if ( segment_t *first = getnseg(0) )
          set_segm_class(first, "CODE");
        char cfgfile[QMAXFILE];
        ioh.get_cfg_filename(cfgfile, sizeof(cfgfile));
        iohandler_t::parse_area_line0_t area_parser(ioh);
        if ( choose_ioport_device2(&ioh.device, cfgfile, &area_parser) )
          ioh.set_device_name(ioh.device.c_str(), IORESP_ALL);
      }
      break;

    case processor_t::ev_oldfile:
    case processor_t::ev_ending_undo:
      load_from_idb();
      break;

    case processor_t::ev_ana_insn:
      return mn103_ana(va_arg(va, insn_t *));

    case processor_t::ev_emu_insn:
      return emu(*va_arg(va, const insn_t *)) ? 1 : -1;

    case processor_t::ev_out_insn:
      mn103_out_insn(*va_arg(va, outctx_t *));
      return 1;

    case processor_t::ev_out_operand:
      {
        outctx_t *ctx = va_arg(va, outctx_t *);
        const op_t *op = va_arg(va, const op_t *);
        return mn103_out_operand(*ctx, *op) ? 1 : -1;
      }

    case processor_t::ev_out_header:
      out_header(*va_arg(va, outctx_t *));
      return 1;

    case processor_t::ev_out_footer:
      out_footer(*va_arg(va, outctx_t *));
      return 1;

    case processor_t::ev_out_segstart:
      {
        outctx_t *ctx = va_arg(va, outctx_t *);
        const segment_t *seg = va_arg(va, const segment_t *);
        out_segment_start(*ctx, *seg);
        return 1;
      }

    case processor_t::ev_get_autocmt:
      {
        qstring *text = va_arg(va, qstring *);
        const insn_t *insn = va_arg(va, const insn_t *);
        const char *description = instruction_description(insn->itype);
        if ( description != nullptr )
        {
          *text = description;
          return 1;
        }
      }
      break;

    case processor_t::ev_privrange_changed:
      helper.create(PROCMOD_NODE_NAME);
      break;

    default:
      break;
  }
  return 0;
}

processor_t LPH =
{
  IDP_INTERFACE_VERSION,
  0x8103,
  PRN_HEX | PR_USE32 | PR_DEFSEG32 | PR_SEGS | PR_RNAMESOK | PR_SEGTRANS,
  0,
  8,
  8,
  short_names,
  long_names,
  assemblers,
  notify,
  register_names,
  qnumber(register_names),
  rVcs,
  rVds,
  0,
  rVcs,
  rVds,
  nullptr,
  return_codes,
  I_null,
  I_last,
  Instructions,
  0,
  { 0, 7, 15, 0 },
  I_rets,
  0,
};
