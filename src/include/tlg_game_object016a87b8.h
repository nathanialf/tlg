/* src/include/tlg_game_object016a87b8.h: the class whose vtable is at
 * 0x16a87b8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A87B8_H
#define TLG_GAME_OBJECT016A87B8_H

#include <float.h>

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_object016aeab0.h"

/* derived names: the class whose vtable is at 0x16a87b8
 * (config/vtables.derived.base.txt, stored by its constructor 0x344670, its
 * row named for it, D15, and by its destructors 0x134d440 and 0x134d4b0),
 * derived from Object016aeab0 (the constructor inlines that class's: the
 * ymm clear from +0x238 and the 3 at +0x248). 0x2a0 bytes (`mov edi, 0x2a0`
 * before operator new in its creator FUN_00344510). -1 at +0x258 from
 * Object016aeab0's constructor with a value; the array at +0x260 gives its
 * block back in the destructor (leaf_0134d440.cpp, the class's key
 * function, where the constructor is defined too). The field names from
 * +0x260 are the type registration's (the creator's records: spaceInfo,
 * aiFlags, pathWalkDoorPos, isFocus, isStrong). */
class Object016a87b8 : public Object016aeab0 /* derived name */
{
  public:
    Object016a87b8(const Name &name); /* 0x344670 */
    virtual ~Object016a87b8();

    /* whether the edge has one of the flags (FUN_003512a0) */
    bool hasAiFlags(u64 flags) const /* derived name */
    {
        return (aiFlags & flags) != 0;
    }

  private:
    u8 unknown25c[0x4];
    /* +0x260: aligned four-float values, emptied by the constructor with a
     * capacity of 0x80 (`mov dword [rbx+0x268], 0; cmp dword [rbx+0x26c],
     * 0x80`, the reallocation of 0x800 bytes aligned 0x10); its lock word at
     * +0x274 */
    Array01343a80<Float4A> spaceInfo;
    float unknown278;      /* +0x278: FLT_MAX from the constructor; not traced */
    float unknown27c;      /* +0x27c: FLT_MAX from the constructor; not traced */
    u32 aiFlags;           /* +0x280 */
    int unknown284;        /* +0x284: 0 from the constructor; not traced */
    float pathWalkDoorPos; /* +0x288: -1.0 from the constructor */
    int isFocus;           /* +0x28c */
    int isStrong;          /* +0x290 */
};

#endif
