/* src/include/tlg_game_component0043c0c0.h: the soldier's component that
 * FUN_0043c0c0 appends codes to (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_COMPONENT0043C0C0_H
#define TLG_GAME_COMPONENT0043C0C0_H

#include "tlg_game_array.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_node.h"

/* derived names: a component (FUN_0046a860 hands one found by its type,
 * FUN_00abec10 its own object, FUN_004702d0 the soldiers of the list at
 * +0x900 of the record at +0x38 of the object at 0x57c9390) with an array of
 * 32-bit codes at +0x400; FUN_0043c0c0 appends a code of at most 0x9a to it
 * and ignores a larger one (`cmp r14d, 0x9a; ja`, unsigned:
 * tlg_game_array.h's push). The callers pass 0x12, 0x55 and 126; what the
 * codes name is not traced. The model's skeleton is at +0xc0
 * (FUN_0045bad0: `mov rax, [rdi + 0xc0]`, its joints looked up by name).
 * The fields at +0x340, +0x380 and +0x430 are the soldier AI modes'
 * (FUN_00acd950, FUN_00acd5b0: the mode's owner through the record at its
 * +0x8 is this component, which FUN_00acd5b0 hands to FUN_0043c0c0). */

/* derived names: the record at +0x340: its Name at +0x24 is compared with
 * "s_Cling_Start" (FUN_00acd5b0) */
struct Motion0043c0c0 { /* derived name */
    u8 unknown0[0x24];
    Name name24; /* +0x24 */
};

/* derived names: the state at +0x380: FUN_00acd950 stores at +0x4 what
 * FUN_00abfac0 returns, or -1 when that equals the int at +0x0 */
struct State00acd950 { /* derived name */
    int unknown0;      /* +0x0 */
    int unknown4;      /* +0x4 */
};

struct Component0043c0c0 : Component00503fb0 {      /* derived name */
    u8 unknown8c[0xc0 - sizeof(Component00503fb0)]; /* not traced */
    Skeleton0148a5e0 skeleton;                      /* +0xc0 */
    u8 unknownc8[0x278];                            /* not traced */
    Motion0043c0c0 *motion340;                      /* +0x340 */
    u8 unknown348[0x38];
    State00acd950 *unknown380; /* +0x380 */
    u8 unknown388[0x78];
    Array05943280<u32> codes; /* +0x400 */
    u8 unknown418[0x18];
    const void *unknown430; /* +0x430; the object's type is not traced */
};

void FUN_0043c0c0(Component0043c0c0 *self, u32 code); /* derived name */

/* derived name: a count for the soldier (FUN_00abec10 acts on 0,
 * FUN_00ac0fa0 on more than 2); 1609 bytes from 0x4593b0, not written: it
 * reads the part at +0x350 as FUN_004553c0 does */
int FUN_004593b0(Component0043c0c0 *soldier);

#endif
