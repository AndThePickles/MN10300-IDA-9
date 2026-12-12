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
5. Select the required configuration and choose **Build > Build Solution**:

   - `IDA32 Release | x64` produces `mn103.dll` for `ida.exe`.
   - `IDA64 Release | x64` produces `mn10364.dll` for `ida64.exe`.

`IDA32` and `IDA64` refer to IDA database address width. Both DLLs are x64
Windows binaries, as required by the IDA SDK 9.0 build instructions. The
MN10300 itself remains a 32-bit processor in either configuration.

Equivalent command from a VS 2022 x64 Native Tools prompt:

    msbuild MN10300_IDA90.sln /m /p:Configuration="IDA32 Release" /p:Platform=x64 /p:IDA_SDK_ROOT=C:\path\to\idasdk90

To build both release variants:

    msbuild MN10300_IDA90.sln /m /p:Configuration="IDA32 Release" /p:Platform=x64 /p:IDA_SDK_ROOT=C:\path\to\idasdk90
    msbuild MN10300_IDA90.sln /m /p:Configuration="IDA64 Release" /p:Platform=x64 /p:IDA_SDK_ROOT=C:\path\to\idasdk90

The build writes:

    bin\procs\mn103.dll
    bin\procs\mn10364.dll
    bin\cfg\mn103.cfg

## Install

Close IDA, then copy the required processor DLL and configuration file into the
matching directories below your IDA installation. Installing both DLLs allows
the processor to appear in both IDA address-width variants:

    <IDA>\procs\mn103.dll
    <IDA>\procs\mn10364.dll
    <IDA>\cfg\mn103.cfg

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

The sources have been compiled and linked directly against IDA SDK 9.0 for
both supported database address widths:

- no `__EA64__`, linked to `x64_linux_gcc_32/libida.so`
- `__EA64__`, linked to `x64_linux_gcc_64/libida64.so`

Both builds export `LPH`. The supplied SDK reports `IDA_SDK_VERSION` 900 and
`IDP_INTERFACE_VERSION` 900. The Visual Studio project follows the SDK's
`install_visual.txt` layout, including the `x64_win_vc_32`/`x64_win_vc_64`
import-library split and explicit `/EXPORT:LPH`.

The Windows DLLs still need to be built with VS2022 and runtime-tested inside
your installed copy of IDA 9.0; Linux link validation cannot replace an actual
Windows IDA loading test.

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
