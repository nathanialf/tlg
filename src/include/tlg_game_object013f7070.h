/* src/include/tlg_game_object013f7070.h: the class with no vtable whose
 * destructor is 0x13f7070 (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_OBJECT013F7070_H
#define TLG_GAME_OBJECT013F7070_H

#include "tlg_game_fademodel01052d30.h"
#include "tlg_game_frame.h"
#include "tlg_game_node.h"
#include "tlg_game_object013f7390.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object016d5528.h"

/* derived names: a class with no vtable whose destructor is FUN_013f7070
 * (leaf_013f7070.cpp): it clears +0xa0 of the target it holds at +0x78 and drops it
 * (the reference emptied by compare-and-swap), then its members go, the
 * names of the two slots at +0x180, the reference and the member at +0x58
 * (Object016d5528, its destructor in line). 0x1f0 bytes: Object01052d30 holds two, at +0x10 and
 * +0x200 (FUN_01052d30). The other members are not traced. */
class Object013f7070
{
  public:
    ~Object013f7070();

    /* derived names: made ready again for the model's bone of the part, with
     * the value kept at +0x54 (func_01061fe0.cpp: in line at 0x1053172,
     * where that is 1, and at 0x105320d, where it is 0) */
    void reset(FadeModel01052d30 *model, int part, int value);

    /* derived name: the two angles and the distance the bone's place is seen under
     * from the model's root frame (func_01061fe0.cpp: in line five times in
     * FUN_010532f0, at 0x1055b65, 0x10564e4, 0x10570bb, 0x1057b8b and 0x105809b). The point is
     * the caller's to name: the loop hands over the frame it has just placed and x is read through
     * that frame's kept address (0x1057bb3, the address loaded at 0x1057b8b), the other sites the
     * member's own field, at its offset (0x10564e9, 0x10580a0) */
    void aim(const Frame016c1128 &root, const Float4A &point);

    /* derived name: where the angles and the distance put the member in the root frame's
     * space, zero before any aim() (func_01061fe0.cpp: in line in FUN_010532f0, 0x10578a0 to
     * 0x10579ac; the same body ends at 0xf996c5 in FUN_00f96d50 and at 0x122a985 in FUN_01228180,
     * both unwritten; that it is a function is inferred from those and from its own test of +0x50,
     * 0x10578a4, behind its caller's at 0x10575ee) */
    Float4A place() const;

    /* the data are Object01052d30's to read and write: FUN_010532f0 stores +0x80
     * (0x1055313, 0x105531a) and switches on +0x40 (0x1055e5b) with no call */
    Frame016c1128 unknown0;  /* +0x0 */
    Frame016c1128 unknown20; /* +0x20: the bone's frame from reset() */
    int unknown40;           /* +0x40 */
    float unknown44;         /* +0x44: degrees, from aim() */
    float unknown48;         /* +0x48: degrees, from aim() */
    float unknown4c;         /* +0x4c: the distance, from aim() */
    int unknown50;           /* +0x50 */
    int unknown54;           /* +0x54: reset()'s third argument */
    Object016d5528 member58; /* +0x58: 0x20 bytes, its list from +0x60 */
    /* +0x78: its hand's target ("HomingHandTarget"), null from the constructor (0x1051ef8), made
     * the first time it is asked for (0x1057e0b), its +0xa0 the world while it is held */
    AtomicRef0045c470<HomingHandTarget> target;
    float unknown80;  /* +0x80: from the model (0x1055313) */
    Float4 unknown84; /* +0x84 */
    u8 unknown94[0xc];
    Frame016c1128 unknowna0; /* +0xa0 */
    Float4A unknownc0;       /* +0xc0: the position at +0x0 from reset() */
    u8 unknownd0[0x30];
    Object013f7390 unknown100; /* +0x100 */
    int unknown1e0;            /* +0x1e0 */
};

#endif
