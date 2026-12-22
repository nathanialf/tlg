/* src/include/tlg_game_object003319f0.h: the object FUN_003319f0 and its
 * siblings are given, and its holder (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT003319F0_H
#define TLG_GAME_OBJECT003319F0_H

#include "tlg_game_fieldvector.h"
#include "tlg_game_array.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_links00aabe40.h"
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

/* derived names: the counted object +0x770 of the object holds: bit 0 of
 * its byte at +0x50 (`and r12b, 1` at 0x32f336, FUN_0032f230) */
struct Held003319f0 : Counted00c14bc0 /* derived name */
{
    u8 unknownc[0x44];
    u8 flags50; /* +0x50 */
};

/* derived names: the object FUN_003319f0, FUN_00331db0, FUN_00331ba0 and
 * FUN_0032f430 are given, the owner of a model's joints at +0xc0 (as
 * Holder002d4140's skeleton); also the object at +0x8 of the argument
 * the tasks' slot 7 is given (FUN_003f4010 appends to its names) */
struct Object003319f0 /* derived name */
{
    /* whether the links are held off: their +0xe8 set and bit 0 of the
     * held object's +0x50, read through a reference of its own, given up
     * before the caller goes on (0x32f305 to 0x32f3e5: raised, read,
     * released, then tested) */
    bool heldOff() const /* derived name */
    {
        Ref00503fb0<Held003319f0> held(held770);
        return record->unknowne8 && (held.get()->flags50 & 1);
    }

    u8 unknown0[0x28];
    Object016b85e0 *unknown28; /* +0x28 */
    u8 unknown30[0x18];
    int kind48; /* +0x48: which of the world's five tables FUN_004070b0 reads */
    u8 unknown4c[0x4];
    FieldVector position; /* +0x50: copied aligned by FUN_0032f430 (0x32f4c0) */
    u8 unknown60[0x60];
    Skeleton0148a5e0 skeleton; /* +0xc0 */
    u8 unknownc8[0x10];
    Array05943280<Name> names; /* +0xd8 */
    u8 unknownf0[0x48];
    Links00aabe40 *record; /* +0x138: handed to FUN_00aaac60 (FUN_003f18f0) */
    u8 unknown140[0x1c8];
    Holder003319f0 *holder; /* +0x308 */
    u8 unknown310[0x12c];
    u8 flags; /* +0x43c: bit 0 cleared by FUN_0032f430 */
    u8 unknown43d[0x173];
    Name target5b0; /* +0x5b0: the name of the target FUN_003f18f0 hands it */
    u8 unknown5b4[0x8];
    int value5bc; /* +0x5bc: the target's value, with its name */
    u8 unknown5c0[0x60];
    Name name620; /* +0x620: FUN_00abb6d0 looks for nodes under it */
    Name name624; /* +0x624: and under it */
    u8 unknown628[0x148];
    Ref00503fb0<Held003319f0> held770; /* +0x770: read by FUN_0032f230 */
};

#endif
