/* src/include/tlg_game_object016a9b50.h: the class whose vtable is at
 * 0x16a9b50, the components of the type D_57d5968 points to (game region;
 * docs/TARGETS.md). Every name here is derived. Its destructor, clear() and
 * creator are in leaf_00471350.cpp. */
#ifndef TLG_GAME_OBJECT016A9B50_H
#define TLG_GAME_OBJECT016A9B50_H

#include "tlg_game_object01343880.h"

/* derived names: the class whose vtable is at 0x16a9b50
 * (config/vtables.derived.base.txt, stored by FUN_004710c0 FUN_00471350), derived from
 * Object01343880 (tlg_game_object01343880.h: slots 5 to 8 are that class's). Its own fields
 * from +0x34 are traced where its destructor FUN_00471350 tears them down
 * (the Names at +0x78, +0x74, +0x38, +0x34) and where clear() FUN_00471240
 * empties them; their meaning is not traced. Its objects are the components
 * of the type D_57d5968 points to (FUN_004710c0 makes them). 0xa0 bytes (the creator's
 * `mov edi, 0xa0`). */
class Object016a9b50 : public Object01343880 /* derived name */
{
  public:
    /* the members default-built (the four Names empty), then clear() */
    Object016a9b50(const Name &name) : Object01343880(name)
    {
        clear();
    }

    virtual ~Object016a9b50();

    void clear(); /* derived name */

    Name name34; /* +0x34: released by the destructor (`mov eax, [rbx+0x34]; shl 5`) */
    /* +0x38: released by the destructor (`mov eax, [rbx+0x38]; shl 5`);
     * compared with the name at 0x57d6b54 by the script function
     * FUN_0046bd20 (`mov eax, [rax+0x38]; cmp eax, [0x57d6b54]`) */
    Name name38;
    int unknown3c;
    int unknown40;
    int unknown44;
    u8 unknown48[0x8];
    int unknown50[8]; /* +0x50: cleared in one 32-byte store */
    int unknown70;
    Name name74; /* +0x74: released by the destructor (`mov eax, [rbx+0x74]; shl 5`) */
    Name name78; /* +0x78: released by the destructor (`mov eax, [rbx+0x78]; shl 5`) */
    /* +0x7c to +0x9b: cleared in one 32-byte store */
    int unknown7c[2];
    int unknown84; /* +0x84: compared with 1 (FUN_0043c7b0) */
    float lean[3]; /* +0x88: the three weights of the slope the soldier leans on */
    int unknown94[2];
    u8 unknown9c[0x4];
};

#endif
