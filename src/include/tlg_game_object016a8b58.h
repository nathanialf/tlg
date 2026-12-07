/* src/include/tlg_game_object016a8b58.h: the class whose vtable is at 0x16a8b58
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8B58_H
#define TLG_GAME_OBJECT016A8B58_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"

/* derived names: the class whose vtable is at 0x16a8b58
 * (config/vtables.derived.base.txt, stored by FUN_00368a80 FUN_00368e70), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Its own fields
 * from +0x24 are traced only where its destructor FUN_00368e70 tears them down
 * (the arrays of Names at +0x50, +0x30, the Names at +0x48, +0x28) and where its
 * constructor FUN_00368a80 sets them (func_0036a1b0.cpp: the arrays with
 * their lock words, filled from that file's two lists of Names).
 * The creator FUN_00368920 allocates 0x68 bytes (`mov edi, 0x68` before operator new). */
class Object016a8b58 : public Object016b9108 /* derived name */
{
  public:
    Object016a8b58(const Name &name); /* FUN_00368a80, its row named after it (D15) */
    virtual ~Object016a8b58();

  private:
    int unknown24; /* +0x24: 2 from the constructor */
    Name name28;   /* +0x28: released by the destructor (`mov eax, [rbx+0x28]; shl 5`) */
    u8 unknown2c[0x4];
    /* +0x30: an array of Names (the block at +0x30, the count at +0x38): the destructor releases each
     * (`mov r12, [r14+0x30]; mov ecx, [r12+rbx*4]` ... `cmp ebx, eax; jb`), then the block */
    Array01343a80<Name> names30;
    Name name48; /* +0x48: released by the destructor (`mov eax, [rbx+0x48]; shl 5`) */
    u8 unknown4c[0x4];
    /* +0x50: an array of Names (the block at +0x50, the count at +0x58): the destructor releases each
     * (`mov r12, [r14+0x50]; mov ecx, [r12+rbx*4]` ... `cmp ebx, eax; jb`), then the block */
    Array01343a80<Name> names50;
};

#endif
