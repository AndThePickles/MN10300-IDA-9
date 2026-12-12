# Decoder regression tests

Run `python tests/validate_tables.py` from a VS2022 Native Tools prompt, or with a C++17 compiler on PATH. Optional CXX selects a compiler executable. The test compiles the production decoder and table in a temporary directory with a small test-only shim; no IDA SDK or firmware is required.

Cases cover long and short calls, 32-bit PC wraparound, absolute and indexed bit operations, unchanged ASR and S2 register decoding, truncated input, and length reachability for every declared encoding rule. This is not an exhaustive operand audit of the ISA and does not validate IDA's emulation callbacks or function recovery. Full AM33/AM33-2 support is still outside the implemented subset.

After building the DLL with the IDA SDK, repeat the IDAPython decode_insn diagnostics and use a fresh IDB with final-pass coagulation disabled. Do not treat a higher function count as proof of correctness; validate code boundaries and references against independent disassembly.
