/* src/include/tlg_game_object058325c8.h: the objects the pointers at
 * 0x58325c8 and 0x58325d8 hold, as the condition callbacks FUN_00b10ec0
 * registers read them (game region; docs/TARGETS.md). Every name here is
 * derived; the objects' other fields and their meaning are not traced. */
#ifndef TLG_GAME_OBJECT058325C8_H
#define TLG_GAME_OBJECT058325C8_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_array.h"
#include "tlg_game_object016b9108.h"

/* derived names: the object at 0x58325c0: a name at +0x20c (FUN_00b10280
 * looks for "_carry_" and "_ladder_" in it) and three ints tested against
 * zero */
struct Object058325c0 { /* derived name */
    u8 unknown0[0x20c];
    Name name20c; /* +0x20c */
    u8 unknown210[0x33c];
    int unknown54c; /* +0x54c */
    u8 unknown550[0x7c];
    int unknown5cc; /* +0x5cc */
    u8 unknown5d0[0x38];
    int unknown608; /* +0x608 */
};

/* derived names: the object at 0x58325c8 */
struct Object058325c8 { /* derived name */
    u8 unknown0[0x1050];
    int unknown1050; /* +0x1050: tested against zero (FUN_00b10280) */
    u8 unknown1054[0x850];
    int unknown18a4; /* +0x18a4: tested against zero (0xb10bbf) */
    u8 unknown18a8[0x7f8];
    int unknown20a0; /* +0x20a0 */
    int unknown20a4; /* +0x20a4: bits 0 to 2, 6 and 7 tested (FUN_00b10510: `mov eax, [rax+0x20a4]; test al, 7`) */
    u8 unknown20a8[0x50];
    /* +0x20f8, +0x2100 and +0x2104: FUN_00b10280 wants the first two
     * between -0.1 and 1 and the third between -45 and 45 */
    float unknown20f8; /* +0x20f8 */
    u8 unknown20fc[0x4];
    float unknown2100; /* +0x2100 */
    float unknown2104; /* +0x2104 */
    u8 unknown2108[0x418];
    int unknown2520; /* +0x2520: tested against zero (FUN_00b106c0) */
    u8 unknown2524[0x3d4];
    /* +0x28f8: names the callbacks look their own up in (the block at
     * +0x28f8, the count at +0x2900: `mov eax, [rbx+0x2900]; mov rcx,
     * [rbx+0x28f8]; cmp edx, [rcx+rsi*4]` at 0xb10ab8) */
    Array05943280<Name> names28f8;
};

/* derived names: the object at 0x58325d8 */
struct Object058325d8 { /* derived name */
    u8 unknown0[0x67c];
    int unknown67c; /* +0x67c: compared with 5 (0xb10a3e) and 15 (FUN_00b105c0) */
    u8 unknown680[0x1598];
    int unknown1c18; /* +0x1c18: compared with 3 (0xb10c2e) and 8 (FUN_00b10250) */
};

/* derived names: the object at 0x58325e0 */
struct Object058325e0 { /* derived name */
    u8 unknown0[0x1e00];
    /* +0x1e00: a counted object FUN_00b106c0 holds a reference to while
     * it compares its name */
    Object016b9108 *unknown1e00;
};

extern Object058325c0 *D_58325c0;
extern Object058325c8 *D_58325c8;
extern Object058325d8 *D_58325d8;
extern Object058325e0 *D_58325e0;

#endif
