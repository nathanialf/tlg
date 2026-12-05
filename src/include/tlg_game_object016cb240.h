/* src/include/tlg_game_object016cb240.h: the class whose vtable is at 0x16cb240
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CB240_H
#define TLG_GAME_OBJECT016CB240_H

#include "tlg_game_lists0135e0d0.h"
#include "tlg_types.h"

/* derived names: the class whose vtable is at 0x16cb240
 * (config/vtables.derived.base.txt, stored by FUN_0135de10 and its
 * destructor FUN_0135c520), whose only virtual is the destructor (the
 * vtable holds two slots). Two sets of five lists of owned items at +0x60
 * and +0xd8, cleared by the destructor's body; the fields before them and
 * the class's size are not traced. The destructor is the class's key
 * function (leaf_0135c520.cpp), so that unit emits the vtable and the
 * destructors. */
class Object016cb240 /* derived name */
{
  public:
    /* FUN_0135de10 (its creators 0x5b05b0 and 0x5c6060): the fields
     * before the lists, the four ints from +0x18 all ones, then the lists made
     * empty, and the float at +0x8 set to 1 at the end of the body (the
     * 0 of the list stays: the arrays' constructors read the thread's
     * heap through memory between the two stores) */
    Object016cb240();

    virtual ~Object016cb240();

  private:
    float unknown8; /* +0x8: 0, then 1.0f */
    u8 unknownc[0x4];
    int unknown10;   /* +0x10 */
    float unknown14; /* +0x14 */
    int unknown18;   /* +0x18: -1 */
    int unknown1c;   /* +0x1c: -1 */
    int unknown20;   /* +0x20: -1 */
    int unknown24;   /* +0x24: -1 */
    int unknown28;   /* +0x28 */
    float unknown2c; /* +0x2c: 5.0f */
    int unknown30;   /* +0x30 */
    float unknown34; /* +0x34 */
    int unknown38;   /* +0x38 */
    float unknown3c; /* +0x3c: 0.2f */
    u8 unknown40[0x20];
    Lists0135e0d0 lists60; /* +0x60 */
    Lists0135e0d0 listsD8; /* +0xd8 */
};

#endif
