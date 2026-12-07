/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a79e8.h"

/* the complete destructor: the links of the object the reference at +0x28
 * holds taken out, then the names released, last first, and the base's
 * destructor (FUN_00ab92c0) tail-called. FUN_00296440, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016a79e8::~Object016a79e8()
{
    unlinkAll(held28);
}

/* the name the first name is set to (func_00c64800.cpp) and the strings of
 * the other two (func_00ad6110.cpp's names are made from the same) */
extern Name D_59396f0;           /* derived name */
extern const char D_15a8cda[33]; /* derived name */
extern const char D_15a8cfb[33]; /* derived name */

/* derived name: slot 8 (FUN_00296460), the arguments not read: the three
 * names set (the second and third interned as references, `mov ecx, 1`),
 * the reference at +0x28 set to a new object of links with room for 512,
 * then linked under the second and third names in the links at +0xd0 of
 * the object at 0x5938c40, as Object016b3a20::slot5 does under its own
 * (leaf_00ad5e20.cpp) */
void Object016a79e8::slot8(Object003319f0 *, void *, Object016a7ea8 *)
{
    name60 = D_59396f0;
    name64 = Name(D_15a8cda, true);
    name68 = Name(D_15a8cfb, true);
    held28.set(FUN_00c63220(0x200));
    FUN_00c633b0(D_5938c40->links, name64, Name(), held28);
    FUN_00c633b0(D_5938c40->links, name68, Name(), held28);
}
