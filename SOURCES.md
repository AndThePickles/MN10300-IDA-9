# Sources and provenance

## Architecture references

The instruction behavior and assembly syntax were checked against:

- Panasonic, *MN10300 Series Cross-Assembler User's Manual*, publication
  13110-051E (January 2003):
  https://archive.org/details/manualzilla-id-5723186

Numerical opcode/mask/operand-field facts were independently cross-checked
against GNU binutils' public MN10300 opcode tables:

- GNU Binutils source, `opcodes/m10300-opc.c`:
  https://sourceware.org/git/?p=binutils-gdb.git;a=blob;f=opcodes/m10300-opc.c
- GNU Binutils source, `opcodes/m10300-dis.c`:
  https://sourceware.org/git/?p=binutils-gdb.git;a=blob;f=opcodes/m10300-dis.c

`opcode_rules.cpp` contains numerical ISA facts expressed in this project's own
declarative data structure. No GNU decoder/disassembler implementation is
copied or linked. GNU binutils itself remains governed by its own license and
is not included in this distribution.

## What is and is not included

Included under 0BSD:

- all `.cpp` and `.hpp` files in this distribution
- Visual Studio solution/project metadata
- the generic configuration file and validation script
- project documentation

Not included or relicensed:

- IDA, the IDA SDK, or Hex-Rays import libraries and headers
- Panasonic manuals
- GNU binutils source or binaries
- firmware, MCU memory maps, or vendor header files
