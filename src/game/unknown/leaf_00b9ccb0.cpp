/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"

/* derived names: one of the renderer's five environment slots (0x60 bytes
 * from +0x3de0), as FUN_00b9ccb0 reads it: taken when its size at +0x8 is
 * set, its flags at +0x5c */
struct Info00b9ccb0 { /* derived name */
    u8 unknown0[0x8];
    void *size; /* +0x8 */
    u8 unknown10[0x5c - 0x10];
    u32 flags; /* +0x5c */
};

/* derived names: the renderer (the object at 0x5835fb0), seen from here */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x12d];
    u8 flags12d; /* +0x12d: bit 0 set with +0x3c8 when slot 0 has the screen's size */
    u8 unknown12e[0x3c8 - 0x12e];
    int unknown3c8; /* +0x3c8 */
    u8 unknown3cc[0x3de0 - 0x3cc];
    Info00b9ccb0 slots[5]; /* +0x3de0 */
};

/* derived names: the record a slot is made for: its slot's handle at +0x38
 * (the index with 0x110), its size at +0x4c and its flags at +0x78 */
struct Record00df2fe0_60 { /* derived name */
    u8 unknown0[0x38];
    u64 handle; /* +0x38 */
    u8 unknown40[0xc];
    int width;  /* +0x4c */
    int height; /* +0x50 */
    u8 unknown54[0x78 - 0x54];
    u32 flags; /* +0x78 */
};

/* derived names: the game (the object at 0x5938c40), seen from here: the
 * screen's size at +0x1d8 */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x1d8];
    int width;  /* +0x1d8 */
    int height; /* +0x1dc */
};

extern Object05938c40 *D_5938c40;

/* derived names: the default environment, found by its name: the flags at
 * +0x2ec of what it holds at +0x2b0 */
struct Settings00b9ccb0 { /* derived name */
    u8 unknown0[0x2ec];
    u32 flags; /* +0x2ec */
};

struct Environment00b9ccb0 : Object016b9108 { /* derived name */
    u8 unknown24[0x2b0 - 0x24];
    Settings00b9ccb0 *settings; /* +0x2b0 */
};

extern const Type00503fb0 *D_59391e8; /* derived name: the environment's type */

void FUN_00dfca70(Info00b9ccb0 *slot, int width, int height, unsigned flags); /* derived name */

/* derived names: the record's slot: the one its handle names, else the
 * first free one made for its size (slot 0 with flags 7, the others with
 * 0x107 and the default environment's flags), the handle then set; the last
 * slot when all are taken */
// NONMATCHING: 525 against 535 bytes, every block and branch the base's (the handle's index with its
// `mov ecx, 0xfffffef0; or rcx, 0x10f` mask, the unrolled search, the last slot's return), left the
// registers and the frame (0x18 against 0x28): the base keeps the slot's offset (`lea r13, [r15 +
// r15*2]` at 0xb9cd66, before the name) live across the name's calls, the renderer in r12 (round
// 1223D, three compiles)
Info00b9ccb0 *FUN_00b9ccb0(Object05835fb0 *renderer, Record00df2fe0_60 *record) /* derived name */
{
    if (record->handle)
        return &renderer->slots[unsigned(record->handle) - 0x110];
    unsigned index;
    unsigned flags;
    int width;
    int height;
    if (renderer->slots[0].size) {
        for (index = 1; index < 5 && renderer->slots[index].size; ++index) {}
        if (index == 5)
            return &renderer->slots[4];
        width = record->width;
        height = record->height;
        Environment00b9ccb0 *environment =
            findNamedOf<Environment00b9ccb0>(Name("_default_env", false), D_59391e8);
        renderer->slots[index].flags = record->flags | environment->settings->flags;
        flags = 0x107;
    } else {
        index = 0;
        width = record->width;
        height = record->height;
        if (width == D_5938c40->width && height == D_5938c40->height) {
            renderer->unknown3c8 = 1;
            renderer->flags12d |= 1;
        }
        flags = 7;
    }
    Info00b9ccb0 *slot = &renderer->slots[index];
    FUN_00dfca70(slot, width, height, flags);
    record->handle = index | 0x110;
    return slot;
}
