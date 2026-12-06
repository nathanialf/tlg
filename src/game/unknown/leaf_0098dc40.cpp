/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: FUN_0098dc40 (called from 13 functions, none traced)
 * empties an object's two arrays, keeping their blocks: the counted
 * references at +0x20 (count +0x28) first, then the 0x60-byte records at
 * +0x8 (count +0x10), whose counted reference at +0x58 is their only member
 * with a destructor; then it hands the object and its second argument to
 * FUN_0098de00 and ends in FUN_0098e470 with 0. */
struct Record0098dc40 { /* derived name */
    u8 unknown0[0x58];
    Ref00503fb0<Object016b9108> held58; /* +0x58 */
};

struct Object0098dc40 { /* derived name */
    u8 unknown0[0x8];
    Array05943280<Record0098dc40> records8;            /* +0x8 */
    Array05943280<Ref00503fb0<Object016b9108>> refs20; /* +0x20 */
};

void FUN_0098de00(Object0098dc40 *object, void *unknown1); /* derived name; not traced */
void FUN_0098e470(Object0098dc40 *object, int unknown1);   /* derived name; not traced */

void FUN_0098dc40(Object0098dc40 *object, void *unknown1) /* derived name */
{
    object->refs20.removeAll();
    object->records8.removeAll();
    FUN_0098de00(object, unknown1);
    FUN_0098e470(object, 0);
}
