// Runs the level scripts of the PC game. They are x86-64 DLLs that import nothing, export setup_bindings, and talk to the engine through function
// pointers with integer and pointer arguments only. The x86-64 code is interpreted; memory is shared with the engine.
#pragma once
#include <stddef.h>
#include <stdint.h>

namespace NLeq {
struct SX64Cpu {
    uint64_t r[16];
    alignas(16) uint8_t x[16][16];
    uint64_t rip;
    int64_t res;    // the result the zero and sign flags come from, sign-extended
    uint8_t pf;     // the byte the parity flag comes from
    uint8_t cf, of;
};
struct SX64Image;
SX64Image *X64Load(const void *file, size_t size, const char *name);  // null: not an x86-64 DLL this file can run
SX64Image *X64LoadFile(const char *path);  // '\\' or '/'
void X64Unload(SX64Image *);
void *X64Export(SX64Image *, const char *name);  // the address in the image, not callable by the engine
void *X64Native(void *address);                  // a callable pointer for an address in an image; any other address comes back unchanged
uint64_t X64Call(void *address, const uint64_t *args, int count);
// One step or a run until rip == stop. False: an instruction this file does not know (see X64Error()).
bool X64Run(SX64Cpu &, uint64_t stop, uint64_t maxsteps, uint64_t *left = nullptr);  // left: maxsteps minus the instructions that ran
const char *X64Error();

// Translated code (arm64 only, port/src/leq_x64_jit.inl): X64Call runs a function as arm64 code, or with X64Run if it cannot be translated
int X64Mode();             // 0 interpreter, 1 translated
void X64SetMode(int);
void X64SetFolder(const char *path);  // where translated code is kept for the next start, a private folder; before the first script is loaded. Null or "": nowhere
bool X64Describe(uint64_t pc, char *out, size_t size);  // "script NAME.dll+0x1234" for an address in an image or in translated code
struct SX64JitStats {
    uint64_t functions, refused, guest, bytes, ns;  // functions done, functions left to the interpreter, their instructions, size of the code, CPU time it took
    uint64_t files;                                 // scripts whose code came from a file instead
    char why[160];                                  // the last refusal
    void (*fail)();                                 // for the test: instead of abort
};
const SX64JitStats &X64Stats();

// For the test
struct SX64Insn {
    int length, base, index, scale, dispat;  // dispat: place of a 32 bit displacement, 0 = none
    int64_t disp;
    bool mem, ripbase, control;
    uint32_t flags;  // the EFLAGS bits that are defined after it
};
bool X64Decode(const uint8_t *code, SX64Insn &);
uint64_t X64Flags(const SX64Cpu &);
void X64SetFlags(SX64Cpu &, uint64_t eflags);
}
