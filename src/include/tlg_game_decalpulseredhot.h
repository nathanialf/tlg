/* src/include/tlg_game_decalpulseredhot.h: DecalPulseRedhot, a decal the
 * redhot group (leaf_007d9450.cpp) keeps (game region; docs/TARGETS.md). The
 * class name and the fields marked registered are the executable's
 * registration of "DecalPulseRedhot"; every other name here is derived. */
#ifndef TLG_GAME_DECALPULSEREDHOT_H
#define TLG_GAME_DECALPULSEREDHOT_H

#include "tlg_math.h"
#include "tlg_game_decal.h"
#include "tlg_game_object016b85e0.h"

/* derived names: where a redhot sits on a node, 0x30 bytes (made by
 * FUN_007d95f0, `mov edi, 0x30` at 0x7d9d2d): the node held by a counted
 * reference, a turn about the node's up axis in degrees, then a point and a
 * second point along the surface's normal, both in the node's own space (the
 * world's points taken through the node's inverse transform at +0xb0, w 1,
 * 0x7d9d73 to 0x7d9e7e) */
struct Anchor007d9f00 {               /* derived name */
    Ref00503fb0<Object016b85e0> node; /* +0x0 */
    float angle;                      /* +0x8 */
    Float4A position;                 /* +0x10 */
    Float4A normal;                   /* +0x20 */
};

/* DecalPulseRedhot (registered: 0xb0 bytes, parent Decal = Decal,
 * its fields "level" +0x98 and "alpha" +0x9c, FUN_007da900 at 0x7dae77): its
 * vtable at 0x16adfe8 (stored by its creator FUN_007d8f60 at 0x7d90d6 and its
 * destructor). Built in line by the creator: Decal's constructor, the vptr,
 * 3 at +0x94, level cleared and the anchor empty (0x7d90d9 to 0x7d90ed);
 * alpha and heat are not set there. */
class DecalPulseRedhot : public Decal
{
  public:
    DecalPulseRedhot(const Name &name) : Decal(name), state(3), level(0.0f), anchor(0) {}

    virtual ~DecalPulseRedhot();

    /* +0x94, derived name: 0 heating (FUN_007d95f0 sets it with alpha 1 and
     * heat 1), 1 once the alpha is full, 3 spent (the constructor's; the
     * group's frame passes it over and removes it) */
    int state;
    float level; /* +0x98: "level" (registered) */
    float alpha; /* +0x9c: "alpha" (registered) */
    /* +0xa0, derived name: the heat given since the group's last frame
     * (FUN_007d95f0: one less the distance over the heat radius, held to
     * 0..1); the frame spends it and clears it */
    float heat;
    u8 unknownA4[0x4];
    Anchor007d9f00 *anchor; /* +0xa8: freed by the destructor */
};

#endif
