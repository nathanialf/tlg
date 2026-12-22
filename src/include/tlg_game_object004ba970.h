/* src/include/tlg_game_object004ba970.h: the record at +0x18 of the record
 * at +0x50 of the record at +0x900 of the object at +0x38 of the object the
 * pointer at 0x57c9390 holds, and the test FUN_004ba970 makes of it (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT004BA970_H
#define TLG_GAME_OBJECT004BA970_H

#include "tlg_game_name.h"
#include "tlg_math.h"
#include "tlg_types.h"

class Object016b9108; /* tlg_game_object016b9108.h */

/* the value its pointer at +0x4e0 holds: a member at +0xd8 handed to
 * FUN_01344a20 (FUN_00ad1c10) */
struct Value004ba970 { /* derived name */
    u8 unknown0[0xd8];
    u8 unknownd8[1]; /* +0xd8: its extent not traced */
};

/* derived names: the fields FUN_004ba970 reads (+0x4e8, +0x568),
 * FUN_00ad1c10's (+0x4e0, the ints at +0x508 and their count at +0x510) and
 * the object at +0x5b8 FUN_00ad1cc0 compares by name with a component's
 * node (leaf_00ad11a0.cpp) */
struct Object004ba970 { /* derived name */
    u8 unknown0[0x40];
    Float4 position; /* derived name: +0x40 (FUN_004ba640) */
    u8 unknown50[0x490];
    Value004ba970 *unknown4e0; /* +0x4e0 */
    int unknown4e8;            /* +0x4e8 */
    u8 unknown4ec[0x1c];
    const int *unknown508; /* +0x508 */
    unsigned unknown510;   /* +0x510 */
    u8 unknown514[0x54];
    Name name568; /* +0x568 */
    u8 unknown56c[0x4c];
    Object016b9108 *unknown5b8; /* +0x5b8 */
};

/* true when the int at +0x4e8 is the one at 0x57d85a4, else false when the
 * Name at +0x568 is empty or names a node with a soldier's component while
 * the game's int at +0xe8 of its record at +0x900 is 0 (leaf_004ba970.cpp) */
bool FUN_004ba970(const Object004ba970 *self);

#endif
