// SPDX-License-Identifier: 0BSD
#include "decoder.hpp"
#include <cassert>
#include <cstdio>
#include <initializer_list>
#include <vector>
#include <algorithm>

static std::vector<uint8_t> memory;
static ea_t base = 0x10000000;
bool is_loaded(ea_t ea) { return ea >= base && ea - base < memory.size(); }
uint8 get_byte(ea_t ea) { assert(is_loaded(ea)); return memory[size_t(ea-base)]; }

static insn_t check(std::initializer_list<uint8_t> bytes, int type, unsigned len,
                    ea_t ea = 0x10000000)
{
    memory.assign(bytes);
    base = ea;
    insn_t insn{};
    insn.ea = ea;
    assert(mn103::decode(insn));
    assert(insn.itype == type && insn.size == len);
    return insn;
}
static void bit_absolute(uint8_t opcode, int type)
{
    auto i = check({0xFE, opcode, 0x34, 0x12, 0xA5}, type, 5);
    assert(i.ops[0].type == o_imm && i.ops[0].value == 0xA5);
    assert(i.ops[1].type == o_mem && i.ops[1].addr == 0x1234);
    assert(i.ops[1].dtype == dt_byte);
}
static void audit_rules()
{
    using namespace mn103;
    // Checks length reachability, not semantic equivalence of aliases.
    for (size_t k = 0; k < opcode_rule_count; ++k)
    {
        const auto &r = opcode_rules[k];
        assert(r.size >= 1 && r.size <= 7);
        assert((r.opcode & r.mask) == r.opcode);
        const unsigned shift = 8 * (std::min<unsigned>(r.size,4)-1);
        bool found = false;
        for (unsigned a = 0; a < 256 && !found; ++a)
        for (unsigned b = 0; b < 256 && !found; ++b)
        {
            if (instruction_size(uint8_t(a),uint8_t(b)) != r.size) continue;
            uint32_t prefix = uint32_t(a) << shift;
            uint32_t pm = 0xFFu << shift;
            if (shift) {
                prefix |= uint32_t(b) << (shift-8);
                pm |= 0xFFu << (shift-8);
            }
            found = (prefix & pm & r.mask) == (r.opcode & pm);
        }
        if (!found) {
            std::fprintf(stderr,"Unreachable rule %zu opcode %08X\n", k, unsigned(r.opcode));
            assert(found);
        }
    }
    std::printf("Length reachability: %zu rules passed\n", opcode_rule_count);
}

int main()
{
    bit_absolute(0x80, I_bset);
    bit_absolute(0x81, I_bclr);
    bit_absolute(0x82, I_btst);
    auto i = check({0xDD, 0x78, 0x56, 0x34, 0x12, 0x80, 0x08}, I_call, 7);
    assert(i.ops[0].type == o_near && i.ops[0].addr == 0x22345678);
    assert(i.ops[1].type == o_reglist && i.ops[1].value == 0x80);
    assert(i.ops[2].value == 8);
    i = check({0xDD, 0xFC, 0xFF, 0xFF, 0xFF, 0, 0}, I_call, 7, 2);
    assert(i.ops[0].addr == 0xFFFFFFFE);
    i = check({0xCD, 0x34, 0x12, 0x40, 4}, I_call, 5);
    assert(i.ops[0].addr == 0x10001234 && i.ops[1].value == 0x40 && i.ops[2].value == 4);
    i = check({0xF8, 0xC8, 1}, I_asr, 3);
    assert(i.ops[0].value == 1 && i.ops[1].reg == rD0);
    i = check({0xFE, 0, 0x78, 0x56, 0x34, 0x12, 0x80}, I_bset, 7);
    assert(i.ops[0].value == 0x80 && i.ops[1].addr == 0x12345678);
    for (unsigned k=0; k<3; ++k) {
        const int types[] = {I_bset, I_bclr, I_btst};
        i = check({0xFA, uint8_t(0xF2 + k*4), 0x80, 4}, types[k], 4);
        assert(i.ops[0].value == 4 && i.ops[1].reg == rA2);
        assert(i.ops[1].type == o_displ && sval_t(i.ops[1].addr) == -128);
    }
    i = check({0x36, 0x00, 0x00}, I_movbu, 3);
    assert(i.ops[1].reg == rD2);
    for (auto bytes : {std::vector<uint8_t>{0xFE}, {0xFE,0x80,0,0}, {0xDD,0,0,0,0,0}, {0xFE,0x83,0,0,0}}) {
        memory = bytes;
        insn_t truncated{};
        truncated.ea = base;
        assert(!mn103::decode(truncated));
    }
    audit_rules();
    std::puts("Decoder operand, length and truncated-input tests passed");
}
