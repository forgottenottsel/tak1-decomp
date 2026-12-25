/* C++ `new` in game code. The game replaces the global operator new with its own allocator, which gcc calls as
 * __builtin_new and __builtin_vec_new. Write PS2_NEW where the game's source had `new`:
 *     Entry *entry = PS2_NEW Entry(key);      s32 *table = PS2_NEW s32[count];
 * On the PS2 it is plain `new`. On the PC it is a placement form that calls the same game functions, so game objects stay
 * at 32-bit addresses and the PC's own global operator new is never replaced. */
#ifndef OPENTAK_PS2_NEW_H
#define OPENTAK_PS2_NEW_H
#ifndef __cplusplus
#error "ps2_new.h is for C++ sources"
#endif
#if defined(__mips__)
#define PS2_NEW new
/* Placement new, for a constructor written as a function: `return new (self) Font();`. The PC takes it from <new>. */
inline void *operator new(__SIZE_TYPE__, void *memory) { return memory; }
#else
#include <stddef.h>
#include <new>
#include "ps2_types.h"
extern "C" void *func_0021D158(u32 size); /* tak1: operator new */
extern "C" void *func_0021D208(u32 size); /* tak1: operator new[] */
struct Ps2GameHeap {};
inline void *operator new(size_t size, const Ps2GameHeap &) { return func_0021D158((u32)size); }
inline void *operator new[](size_t size, const Ps2GameHeap &) { return func_0021D208((u32)size); }
/* Called only if a constructor throws, which game code never does. */
inline void operator delete(void *, const Ps2GameHeap &) {}
inline void operator delete[](void *, const Ps2GameHeap &) {}
/* Braces, not parentheses: before a plain struct name clang reads `Ps2GameHeap()` as a function type. */
#define PS2_NEW new (Ps2GameHeap{})
#endif
#endif
