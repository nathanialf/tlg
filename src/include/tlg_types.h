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

/* Takes a function in line at every call whatever its cost (the compiler's
 * always-inline attribute). On slerp() (tlg_game_vector.h, D168) and the
 * collision dispatcher's two dispatches (tlg_hk_reflect.h, D174).
 * Measured: the base holds its body in line at every site read, in files with
 * up to 18 of them (nine functions read one file's VECTOR_W, 0x5ad7990; ten
 * sites read 0x5ad5380), where this compiler's file stage prices the body at 495 to 555
 * against a limit of 325 and keeps a second use as a call; the link then takes
 * it in line too late (seventeen functions differ from the base).
 * Excluded, by bytes: a body of whole-vector reads, which would pass the
 * limit: the arc reads `from` by lanes from four addresses (0xf401b5 to
 * 0xf40211) and the dot product's operands stand as four float loads alone
 * order them (0x60f968 to 0x60f983); and one copy for all: FUN_00f6ee70, the
 * one called function with this body, is another file's (its VECTOR_W is
 * 0x5ace8f0), called beside bodies in line in FUN_00fac240 and FUN_0123ed80.
 * Not excluded: a macro with the body's text, which no byte tells from this;
 * and a cheaper body of plain floats (the nearest found costs 335). */
#define FORCEINLINE inline __attribute__((always_inline)) /* derived name */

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
