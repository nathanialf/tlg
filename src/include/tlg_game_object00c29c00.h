/* src/include/tlg_game_object00c29c00.h: the class whose vtable is at
 * 0x16b8488 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered field's. */
#ifndef TLG_GAME_OBJECT00C29C00_H
#define TLG_GAME_OBJECT00C29C00_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b85e0.h"

/* derived name: run on the decals before their array's destructor
 * (FUN_00c2a490, its body not written) */
void FUN_00c2a490(Object0134f620 *self);

/* derived names: the class whose vtable is at 0x16b8488
 * (config/vtables.derived.base.txt), registered as "DecalGroup" (type record
 * 0x5938708, 0x270 bytes, parent "Entity", its field "Decal" at +0x238:
 * regs.txt); the base of the classes whose destructors are FUN_007d9450,
 * FUN_00b0ccb0 and FUN_00b0d9e0. Its destructor FUN_00c29c00 is the key
 * function (leaf_00c29c00.cpp). */
class Object00c29c00 : public Object016b85e0 /* derived name */
{
  public:
    /* defined in leaf_00c29c00.cpp, inlined by the link in the creators
     * (FUN_007d9220, FUN_00b0cac0, FUN_00b0d7f0, FUN_00c29a60): the base's
     * constructor 0xc55320 a call, the vptr, the array's three fields in one
     * 16-byte zero, its owner's index and its lock, then the two bounds in
     * one 32-byte constant (0x14e4cc0). Out of the unit, the derived
     * constructor's 16-store chunk starts at its own vptr (cookbook 13680):
     * FUN_007d9220's radius..coolingAlphaTime in one ymm (0x14e4ce0). */
    Object00c29c00(const Name &name);

    virtual ~Object00c29c00();

    /* slot 10: the group's frame, handed the frame's time (the float FUN_00b0da90 subtracts
     * from each decal's alpha); DecalGroup's own is the empty 0x1af750 (the vtable at
     * 0x16b8488, its slot 10 at 0x16b84e8) */
    virtual void update(float time); /* derived name */

    /* the decal at `index` removed: its reference dropped, the references
     * behind it moved down by memmove and the count lowered; an index past
     * the count is reported instead (FUN_00c29d60, the message at 0x15b1b05) */
    void removeDecal(unsigned index); /* derived name */

    /* the decals replaced by those of `decals` under the array's lock, then
     * the bounds made again from each (leaf_00c2a2e0.cpp) */
    void FUN_00c2a2e0(const Array01343a80<Ref00503fb0<Object016b9108>> &decals);

    /* the bounds grown by a decal's (its body not written) */
    void FUN_00c29e60(Object016b9108 *decal);

    Array01343a80<Ref00503fb0<Object016b9108>> Decal; /* +0x238 */
    Float4A boundsMin;                                /* +0x250 (derived name) */
    Float4A boundsMax;                                /* +0x260 (derived name) */
};

#endif
