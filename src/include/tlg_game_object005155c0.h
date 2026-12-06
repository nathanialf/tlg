/* src/include/tlg_game_object005155c0.h: an object whose state is copied to
 * another of its kind (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT005155C0_H
#define TLG_GAME_OBJECT005155C0_H

#include "tlg_game_node.h"
#include "tlg_simd.h"
#include "tlg_types.h"

/* derived names: the object FUN_005155c0 copies (not traced); the fields
 * FUN_003c8010 copies after it, each by its offset and width, and the
 * counted reference at +0x400 it fills when empty. Their meaning is not
 * traced. */
struct Object005155c0 { /* derived name */
    u8 unknown0[0x268];
    int count268; /* +0x268: handed to FUN_005155c0 by address */
    u8 unknown26c[0x64];
    Vec4 unknown2d0; /* +0x2d0 */
    Vec4 unknown2e0; /* +0x2e0 */
    Vec4 unknown2f0; /* +0x2f0 */
    Vec4 unknown300; /* +0x300 */
    u8 unknown310[0x20];
    int unknown330; /* +0x330 */
    int unknown334; /* +0x334 */
    int unknown338; /* +0x338 */
    int unknown33c; /* +0x33c */
    u8 unknown340[0x60];
    int unknown3a0; /* +0x3a0 */
    int unknown3a4; /* +0x3a4 */
    int unknown3a8; /* +0x3a8 */
    int unknown3ac; /* +0x3ac */
    int unknown3b0; /* +0x3b0 */
    int unknown3b4; /* +0x3b4 */
    u8 unknown3b8[0x8];
    Vec4 unknown3c0; /* +0x3c0 */
    u8 unknown3d0[0x30];
    AtomicRef0045c470<Object016b9108> held400; /* +0x400 */
};

/* copies the source's state into the destination (not traced; it returns
 * at once when both are the same) */
void FUN_005155c0(Object005155c0 *destination, Object005155c0 *source, int *count,
                  int unknown); /* derived name */

#endif
