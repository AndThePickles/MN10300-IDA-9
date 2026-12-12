#!/usr/bin/env python3
# SPDX-License-Identifier: 0BSD
"""Compile the production decoder with a minimal SDK-free test shim."""
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
SHIM = r'''
#pragma once
#include <cstddef>
#include <cstdint>
using std::size_t;
using uint8 = uint8_t;
using uint16 = uint16_t;
using ea_t = uint64_t;
using uval_t = uint64_t;
using sval_t = int64_t;
constexpr int UA_MAXOP = 8;
#define idaapi
template<class T, size_t N> constexpr size_t qnumber(const T (&)[N]) { return N; }
enum optype_t { o_void, o_reg, o_imm, o_near, o_mem, o_phrase, o_displ, o_reglist };
enum dtype_t { dt_byte, dt_word, dt_dword, dt_code };
enum { rA0, rA1, rA2, rA3, rD0, rD1, rD2, rD3, rMDR, rPSW, rSP };
constexpr uint8 PHRASE_HAS_INDEX = 1, MN103_NUMERIC_SIGNED = 1;
struct op_t {
    optype_t type = o_void;
    dtype_t dtype = dt_byte;
    uint8 n = 0, offb = 0, specflag1 = 0, specflag2 = 0;
    int reg = 0, phrase = 0;
    ea_t addr = 0;
    uval_t value = 0;
};
struct insn_t {
    ea_t ea = 0;
    uint16 itype = 0, size = 0;
    op_t ops[UA_MAXOP] = {};
};
bool is_loaded(ea_t ea);
uint8 get_byte(ea_t ea);
'''

def main():
    cxx = os.environ.get('CXX') or shutil.which('cl') or shutil.which('c++') or shutil.which('g++')
    if not cxx:
        raise SystemExit('Run from a VS2022 Native Tools prompt or install a C++17 compiler.')
    with tempfile.TemporaryDirectory() as tmp:
        d = Path(tmp)
        for name in ('decoder.cpp', 'decoder.hpp', 'opcode_rules.cpp'):
            shutil.copyfile(ROOT / name, d / name)
        shutil.copyfile(ROOT / 'tests' / 'decoder_test.cpp', d / 'decoder_test.cpp')
        source = (ROOT / 'instructions.hpp').read_text(encoding='utf-8')
        enum = source[source.index('enum instruction_id_t'):source.index('extern const instruc_t')]
        (d / 'mn103.hpp').write_text(SHIM + '\n' + enum, encoding='utf-8')
        exe = d / ('decoder_test.exe' if os.name == 'nt' else 'decoder_test')
        sources = ['decoder.cpp', 'opcode_rules.cpp', 'decoder_test.cpp']
        if Path(cxx).stem.lower() == 'cl':
            cmd = [cxx, '/nologo', '/EHsc', '/std:c++17', *sources, '/Fe:' + str(exe)]
        else:
            cmd = [cxx, '-std=c++17', '-Wall', '-Wextra', *sources, '-o', str(exe)]
        subprocess.run(cmd, cwd=d, check=True)
        subprocess.run([str(exe)], cwd=d, check=True)

if __name__ == '__main__':
    main()
