/* src/include/tlg_game_object013b58e0.h: a record of 0x1f0 bytes held by
 * value in three arrays of a frame's block (tlg_game_object00d24b20.h; game
 * region, docs/TARGETS.md). derived names throughout. */
#ifndef TLG_GAME_OBJECT013B58E0_H
#define TLG_GAME_OBJECT013B58E0_H

#include "tlg_types.h"
#include "tlg_game_node.h"

/* derived names: a record without a vtable: its destructor destroys its
 * members from the last to the first, each a counted reference dropped with
 * its pointer cleared first. The callers destroy the elements of an array
 * with it, 0x1f0 bytes apart (`imul rdi, rax, 0x1f0; add rdi, [r14+0x2c8];
 * call 0x13b58e0` at 0xd256c2). The record's other fields and the referenced
 * objects' classes are not traced. */
struct Object013b58e0 /* derived name */
{
    ~Object013b58e0();

    u8 unknown0[0x1d0];
    Ref00503fb0<Object016b9108> unknown1d0; /* +0x1d0 */
    u8 unknown1d8[0x8];
    Ref00503fb0<Object016b9108> unknown1e0; /* +0x1e0 */
    u8 unknown1e8[0x8];
};

#endif
