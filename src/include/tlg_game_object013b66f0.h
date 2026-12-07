/* src/include/tlg_game_object013b66f0.h: the 0x6e0-byte record FUN_00d317f0
 * keeps 64 of from its +0x320 (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT013B66F0_H
#define TLG_GAME_OBJECT013B66F0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"

/* derived names: what the constructor (FUN_013b66f0, out of line, called
 * for each of the 64) sets: the pointer at +0x140 cleared, two arrays with
 * their locks at +0x160 and +0x178, fourteen more from +0x198, 0x18 bytes
 * apart (their element types not traced), and the 16 bytes at +0x328
 * cleared; the rest is left as it is */
struct Object013b66f0 {
    u8 unknown0[0x140];
    void *unknown140; /* +0x140 */
    u8 unknown148[0x160 - 0x148];
    Array01343a80<u32> array160; /* +0x160 */
    Array01343a80<u32> array178; /* +0x178 */
    u8 unknown190[0x198 - 0x190];
    Array01343a80<u32> arrays[14]; /* +0x198 */
    u8 unknown2e8[0x328 - 0x2e8];
    u64 unknown328; /* +0x328 */
    u64 unknown330; /* +0x330 */
    u8 unknown338[0x6e0 - 0x338];

    Object013b66f0();
};

#endif
