/* src/include/tlg_game_object003319f0.h: the object FUN_003319f0 and its
 * siblings are given, and its holder (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT003319F0_H
#define TLG_GAME_OBJECT003319F0_H

#include "tlg_game_array.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_math.h"

/* derived names: the holder at +0x308 of the object: its children's array
 * at +0x28 */
struct Holder003319f0 /* derived name */
{
    u8 unknown0[0x28];
    Array05943280<Object016b85e0 *> children; /* +0x28 */
};

class Object016b85e0; /* tlg_game_object016b85e0.h: the scene node */

/* derived names: the record at +0x138 of the object (FUN_003f18f0 hands it
 * to FUN_00aaac60): its target at +0x30, and the target's item at +0x28
 * (FUN_00aba610 compares it with its own) */
struct Target003319f0 { /* derived name */
    u8 unknown0[0x28];
    Object016b9108 *item; /* +0x28 */
};

struct Record003319f0 { /* derived name */
    u8 unknown0[0x30];
    Target003319f0 *target; /* +0x30 */
};

/* derived names: the object FUN_003319f0, FUN_00331db0, FUN_00331ba0 and
 * FUN_0032f430 are given, the owner of a model's joints at +0xc0 (as
 * Holder002d4140's skeleton); also the object at +0x8 of the argument
 * the tasks' slot 7 is given (FUN_003f4010 appends to its names) */
struct Object003319f0 /* derived name */
{
    u8 unknown0[0x28];
    Object016b85e0 *unknown28; /* +0x28 */
    u8 unknown30[0x20];
    Float4A position; /* +0x50 */
    u8 unknown60[0x60];
    Skeleton0148a5e0 skeleton; /* +0xc0 */
    u8 unknownc8[0x10];
    Array05943280<Name> names; /* +0xd8 */
    u8 unknownf0[0x48];
    Record003319f0 *record; /* +0x138: handed to FUN_00aaac60 (FUN_003f18f0) */
    u8 unknown140[0x1c8];
    Holder003319f0 *holder; /* +0x308 */
    u8 unknown310[0x12c];
    u8 flags; /* +0x43c: bit 0 cleared by FUN_0032f430 */
    u8 unknown43d[0x173];
    Name target5b0; /* +0x5b0: the name of the target FUN_003f18f0 hands it */
    u8 unknown5b4[0x8];
    int value5bc; /* +0x5bc: the target's value, with its name */
};

#endif
