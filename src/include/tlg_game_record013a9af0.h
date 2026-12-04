/* src/include/tlg_game_record013a9af0.h: the 64-byte records FUN_00c68570
 * hands to FUN_00d2fa60, and what FUN_00d2fa60 takes from them (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD013A9AF0_H
#define TLG_GAME_RECORD013A9AF0_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_simd.h"

/* derived names: two counted objects handed over together; FUN_00c68570
 * builds one on its stack from the references at +0x0 and +0x8 of each of
 * its records (Record013a9af0: one 16-byte copy) and passes its address */
struct Held00d2fa60 { /* derived name: each pointer copied, then given its reference */
    Object016b9108 *first;
    Object016b9108 *second;
};

/* derived names: two vectors (FUN_00c68570 passes +0x10 of its record),
 * copied into the record one at a time (two aligned 16-byte copies; the
 * struct assigned whole is one 32-byte memcpy, `vmovups ymm0`) */
struct Pair00d2fa60 { /* derived name */
    Vec4 first;
    Vec4 second;
};

struct Owner00d2fa60; /* derived name: leaf_00d2fa60.cpp */

void FUN_00d2fa60(Owner00d2fa60 *owner, const Name &name, int a, int b, void *pointer,
                  const Held00d2fa60 &held, const Pair00d2fa60 &vectors, int c); /* derived name */

/* derived names: a record with no virtual function whose destructor is a
 * function of its own (0x13a9af0, called by FUN_00c67250, FUN_00c68570 and
 * FUN_00d392f0): its members released last first (the name at +0x30, the
 * reference at +0x8, the reference at +0x0). The fields from +0x10 are
 * what FUN_00c68570 hands FUN_00d2fa60. 64 bytes (`shl rdi, 6`). */
struct Record013a9af0 /* derived name */
{
    ~Record013a9af0();

    Ref00503fb0<Object016b9108> held0; /* +0x0 */
    Ref00503fb0<Object016b9108> held8; /* +0x8 */
    Pair00d2fa60 vectors;              /* +0x10 */
    Name name30;                       /* +0x30 */
    int unknown34;                     /* +0x34 */
    u16 unknown38;                     /* +0x38 */
    u16 unknown3a;                     /* +0x3a */
    u8 unknown3c[0x4];
};

#endif
