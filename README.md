# MN10300 processor module for IDA 9.0

An independently written, 0BSD-licensed processor module for the original
Panasonic/Matshita MN10300 instruction set. It targets the exact IDA SDK 9.0
directory/API structure and includes a Visual Studio 2022 solution.

This is a processor module, not a file-format loader. For raw firmware, use
IDA's built-in Binary file loader, select `mn103` as the processor, and provide
the ROM load address that is correct for the target device.

## Scope

- 362 declarative encoding rules (359 existing base rules and three AM33-2 absolute bit operations)
- instruction lengths from 1 through 7 bytes
- register, immediate, PC-relative, memory, indexed, displacement, and
  MOVM/CALL register-list operands
- code/data cross-references and ordinary fall-through analysis
- generic output syntax and optional I/O configuration file
- limited AM33-2 support: BSET/BCLR/BTST with absolute 16-bit addressing; other AM33/AM33-2 extension instructions are not implemented

## Requirements

- Visual Studio 2022 with the Desktop development with C++ workload
- the IDA SDK 9.0 package from Hex-Rays
- 64-bit IDA 9.0 for Windows

No decompiler component is required. The IDA edition must permit loading native
SDK processor modules. The SDK license and your IDA license still apply to
those separately supplied products; this repository does not redistribute any
Hex-Rays files.

## Build with Visual Studio 2022

1. Extract the IDA 9.0 SDK somewhere outside this project.
2. Set an environment variable named `IDA_SDK_ROOT` to the extracted SDK root.
   Both layouts below are recognized:

       IDA_SDK_ROOT\include\ida.hpp
       IDA_SDK_ROOT\src\include\ida.hpp

3. Start a new shell/Visual Studio instance so it sees the variable.
4. Open `MN10300_IDA90.sln`.
5. Select `IDA64 Release | x64` (or `IDA64 Debug | x64`) and choose **Build > Build Solution**.

IDA 9.0 uses a 64-bit database even for 32-bit target processors. The MN10300
remains a 32-bit target; this module uses the `__EA64__` SDK ABI and links to
`lib\x64_win_vc_64\ida.lib`. There is no IDA32 build configuration.

From a VS2022 x64 Native Tools prompt:

    set "IDA_SDK_ROOT=C:\path\to\idasdk90"
    python tests\validate_tables.py
    msbuild MN10300_IDA90.sln /m /t:Rebuild /p:Configuration="IDA64 Release" /p:Platform=x64

The build writes:

    bin\procs\mn10364.dll
    bin\cfg\mn103.cfg

## Install

Close IDA and back up the existing module and configuration before replacing
them. Copy these files to the matching directories in the IDA installation:

    <IDA>\procs\mn10364.dll
    <IDA>\cfg\mn103.cfg

The 64-bit output name is retained pending runtime validation. If your IDA
installation uses unsuffixed processor module filenames, check its existing
module naming convention before installing; do not install two copies of the
same processor module.

The configuration file intentionally contains no guessed peripheral addresses.
Add device-specific ports only when the exact MCU memory map is known.

## Load raw firmware

1. Open the firmware and choose **Binary file** when IDA asks for the format.
2. Choose `Panasonic/Matshita MN10300` when asked for the processor.
3. Enter the correct loading address and ROM/RAM segmentation for the device.
4. Locate the reset/vector table from the device hardware manual and create the
   relevant code entry points.

Selecting an incorrect base address does not prevent decoding, but it makes
PC-relative targets, vectors, and references misleading.

## Validation status

The decoder regression harness passed all 362 rule length-reachability checks
and its operand, length and truncated-input tests under MSVC 14.44. An
IDA64 Release build compiled and linked successfully against IDA SDK 9.0
on Windows on 2026-12-12 (commit e9f66cd), with 181 warnings and no errors.
The SDK supplied `x64_win_vc_64\ida.lib`, but no 32-bit IDA import library.

The subsequent build cleanup removes the obsolete IDA32 configurations,
makes the missing-library diagnostic more specific, eliminates the duplicate
explicit LPH export, and makes four bounded register-ID conversions explicit.
Rebuild and runtime verification of this cleanup remain pending.

Run the standalone decoder regression harness from a VS2022 x64 Native Tools prompt (or a shell with a C++17 compiler on PATH). It compiles the actual decoder and opcode table against a test-only IDA type shim; it does not test IDA integration:

    python tests\validate_tables.py

## License and provenance

All implementation files in this project are offered under the Zero-Clause
BSD (0BSD) license. It permits use, modification, and distribution for any
purpose without an attribution or source-distribution condition.
Instruction-set facts and provenance are recorded in `SOURCES.md`.

The 0BSD license covers this project's original code. It does not relicense the
IDA SDK, IDA itself, manufacturer manuals, or any other separately obtained
material.
