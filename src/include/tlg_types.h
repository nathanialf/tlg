/* Shared fixed-width types for the rebuilt sources. The build is freestanding
 * (-nostdinc): nothing from a host libc is included. */
#ifndef TLG_TYPES_H
#define TLG_TYPES_H

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long s64;
typedef unsigned long u64;
typedef float f32;
typedef double f64;

/* Keeps a function out of line at every call (the compiler's never-inline
 * attribute). The base shows the developers marked these: each marked body is
 * byte-equal to the base's and far under the link's inline threshold (cost
 * about 80 against 262 with its bonuses), the game is one object, yet the base
 * calls each at every site and inlines it at none; and a marked constructor's
 * complete-object form is a single `jmp` to its base-object form (FUN_0020c3b0
 * -> FUN_0020d740, FUN_00206950 -> FUN_00206a90), where without the mark both
 * forms are taken into the caller and neither is emitted. */
#define NOINLINE __attribute__((noinline))

/* the engine's compiler barrier: an empty assembly statement. It emits
 * nothing; to the compiler it is a statement with effects it cannot see,
 * and clang adds `~{flags}` to every x86 asm (cfe-3.7.1
 * lib/Basic/Targets.cpp:2280), so it ends the flags of what stands before
 * it. It clobbers memory, as a barrier does: the stores before it stay
 * before it (the base keeps a spill ahead of the lock's address at 0xc5740c
 * and 0xc5765c; docs/DECISIONS-2.md D108, addendum). Used where a
 * lock is taken by an exchange: tryLock (tlg_game_node.h) and lockBucket
 * (tlg_game_namebuckets.h) */
#define COMPILER_BARRIER() __asm__ __volatile__("" ::: "memory") /* derived name */

#endif
