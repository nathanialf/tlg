/* src/include/tlg_game_result00eac420.h: what the mesh queries hand back
 * for a triangle (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_RESULT00EAC420_H
#define TLG_GAME_RESULT00EAC420_H

#include "tlg_simd.h"
#include "tlg_types.h"

/* derived names: what FUN_00eac420 writes, its two words at +0x8 and
 * +0x10 and three points from +0x20 (the base's 0xea2e80 copies them).
 * FUN_00eac1c0 fills it: the mesh shape at +0x0 and the user data at +0x8
 * (cleared together, one 16-byte store at 0xeac1f2), the triangle's key at
 * +0x10 (-1 for none) and the triangle's three vertices in the world.
 * The first two words are one 16-byte aligned member: cleared whole by
 * FUN_00eac1c0 (`vmovaps [r15], xmm0`, 0xeac1f2) and copied whole by
 * FUN_00eac420 (`vmovdqa xmm0, [rbp-0xd90]` at 0xeac7ad, stored at
 * 0xeac7c9). */
struct alignas(16) Head00eac420 { /* derived name */

    u64 unknown0; /* +0x0 */
    u64 unknown8; /* +0x8 */
};

struct Result00eac420 { /* derived name */
    Head00eac420 head;
    int unknown10;
    u8 unknown14[0xc];
    Vec4 unknown20;
    Vec4 unknown30;
    Vec4 unknown40;
};

#endif
