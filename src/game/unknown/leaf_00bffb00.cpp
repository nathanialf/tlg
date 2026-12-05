/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b7e18.h"

/* derived names: the object at 0x5938c40 holds at +0xb8 the list the
 * constructor below adds its object to (FUN_00bed900) */
struct List00bed900; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0xb8];
    List00bed900 *unknownb8; /* +0xb8 */
};

extern Object05938c40 *D_5938c40;

/* derived name: puts the object in its class's list (leaf_00bed900.cpp);
 * the reference is passed by value (a temporary at [rbp-0x28]). With its
 * body in the module the reference is known unchanged after the call, so
 * the base's split of the call at the null test of `this` follows */
void FUN_00bed900(List00bed900 *list, AtomicRef0045c470<Object016b9108> object);

/* derived name: the constructor (FUN_00bff9d0): the bases built from the
 * name, the members set, then the object adds a reference to itself to the
 * list the object at 0x5938c40 holds at +0xb8 (Object016d1e20's shape,
 * leaf_00ceae70.cpp). Its creator FUN_00bfe140 calls it. */
Object016b7e18::Object016b7e18(const Name &name)
    : Object01343880(name), curveData48(), target50(), property58(), weight5c(1.0f), flags60(5),
      command64(0), time68(0.0f), tag6c()
{
    FUN_00bed900(D_5938c40->unknownb8, AtomicRef0045c470<Object016b9108>(this));
}

/* derived names: slot 7 of the vtable at 0x16b7e18 (its pointer at
 * 0x16b7e60): sets the command at +0x64 to 1 when bit 0 of the flags at
 * +0x60 is set (`testb $1`) */
void Object016b7e18::FUN_001af750()
{
    if (flags60 & 1)
        command64 = 1;
}
