/* src/include/tlg_game_object016c7348.h: the class whose vtable is at
 * 0x16c7348, a member of game classes (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016C7348_H
#define TLG_GAME_OBJECT016C7348_H

#include "tlg_game_request00912740.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the request of kind 0xc (tlg_game_request00912740.h) whose
 * vtable is at 0x16c7348 (config/vtables.derived.base.txt), 0x40 bytes
 * (+0x240 of the 0x3b0-byte Object016b2468, before its member at +0x280;
 * +0x2d0 of Object016a7be0): its two slots the folded empty destructors
 * 0x1af750 and 0x21a00, as Object016c7368's, so the destructor is empty and
 * in line. Its constructor is in line in its holders' (FUN_00a7d7e0: `mov
 * dword [r13+0x248], 0xc`, the vptr, zero at +0x250 (`vmovups`), the four 1.0s of the
 * constant at 0x153d290 at +0x260, `mov qword [r13+0x270], 0`). The readers
 * are not traced. */
class Object016c7348 : public Request00912740 /* derived name */
{
  public:
    Object016c7348()
        : Request00912740(12), unknown10(0, 0, 0, 0), unknown20(1.0f, 1.0f, 1.0f, 1.0f),
          unknown30(0), unknown34(0)
    {
    }

    virtual ~Object016c7348() {}

    u8 unknownc[0x4]; /* +0xc: not stored by the constructor */
    /* +0x10, +0x20: four floats each, not aligned (the stores `vmovups`,
     * the 1.0s loaded with `vmovaps` from the constant) */
    Float4 unknown10;
    Float4 unknown20;
    /* +0x30, +0x34: two ints, a store each at 0x29bf40 and 0x29bf4b and at
     * 0x2c0ddb and 0x2c0de6, one 8-byte store at 0xa7db2d */
    int unknown30;
    int unknown34;
    u8 unknown38[0x8]; /* +0x38: not traced */
};

#endif
