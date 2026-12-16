/* src/include/tlg_game_object016b5f18.h: the class whose vtable is at
 * 0x16b5f18, registered "TricoCharacterAutoEmitter" (game region;
 * docs/TARGETS.md). The field names in quotes are the registration's; every
 * other name here is derived. */
#ifndef TLG_GAME_OBJECT016B5F18_H
#define TLG_GAME_OBJECT016B5F18_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived names: the 64-byte element of the array at +0x50 of the class
 * below: a block at +0x20 and a counted reference at +0x38, released for
 * each element when the array is destroyed (0xb43816: `mov r13, rbx; shl
 * r13, 6; mov r14, [r12+r13+0x38]`). The rest is not traced. */
struct Element00b43600 { /* derived name */
    u8 unknown0[0x20];
    OwnedBlock05943280 block20; /* +0x20 */
    u8 unknown28[0x10];
    Ref00503fb0<Object016b9108> ref38; /* +0x38 */
};

/* derived name: the counted object the array at +0x38 of the class below
 * refers to (the registration's "TricoCharacterAutoDefinition", a type of
 * 0x90 bytes); nothing of it is traced but its base. */
class Node00b43600 : public Object016b9108 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b5f18
 * (config/vtables.derived.base.txt, stored by FUN_00b433c0 FUN_00b43600):
 * FUN_0092ddb0 registers it (FUN_00cbb0e0 at 0x9476c2: the name
 * "TricoCharacterAutoEmitter", the parent "EntityExt", the size 0xa8), so
 * its base is Object01343880 (its slots 5 to 8 are that class's: 0x58a0,
 * 0x1343880, 0x1af750 twice). Its destructor FUN_00b43600 releases the
 * members, then the base's. The three arrays are the locked arrays of
 * tlg_game_array01343a80.h: the creator stores each lock's 0 after the
 * owner's index (0xb4351d, 0xb43553, 0xb43589). */
class Object016b5f18 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator FUN_00b433c0: the members in their order
     * (0xb434ea to 0xb435bc) */
    Object016b5f18(const Name &name)
        : Object01343880(name), Flags(1), WaterHeight(-5.15f), unknown9c(100)
    {
    }

    virtual ~Object016b5f18();

  private:
    int Flags; /* +0x34: "Flags" */
    Array01343a80<AtomicRef0045c470<Node00b43600>>
        refs38; /* +0x38: "TricoCharacterAutoDefinition", an array of counted references (references to a class of its own: the instantiation has this one caller, and its destructor is inlined) */
    Array01343a80<Element00b43600> array50; /* +0x50: an array of 64-byte elements */
    u8 unknown68[0x8];
    Array01343a80<Name> names70; /* +0x70: "Names", an array of Names */
    float WaterHeight;           /* +0x88: "WaterHeight" */
    u8 unknown8c[0x4];
    AtomicRef0045c470<Object016b9108> held90; /* +0x90: a counted reference */
    Name name98;                              /* +0x98 */
    int unknown9c;                            /* +0x9c: 100 from the constructor */
    AtomicRef0045c470<Object016b9108> helda0; /* +0xa0: a counted reference */
};

#endif
