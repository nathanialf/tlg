/* src/include/tlg_game_object016b78f0.h: the class whose vtable is at
 * 0x16b78f0, a base of other game classes (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B78F0_H
#define TLG_GAME_OBJECT016B78F0_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b9108kind.h"

/* derived names: what a blend keeps in a behaviour's list (FUN_00586150,
 * FUN_00c0c0b0: 0xc0c28d and 0xc0c294 store the two indices): the value it
 * blends by and the children it lies at and goes to, -1 for none */
struct BlendValue016b78f0 {
    float value; /* +0x0 */
    int from;    /* +0x4 */
    int to;      /* +0x8 */
};

/* derived names: the class whose vtable is at 0x16b78f0
 * (config/vtables.derived.base.txt, stored by its constructors FUN_00ae8350
 * and FUN_00bdd0d0 and its destructor FUN_00bde1c0, whose row is named for
 * it, D15), derived from Object016b9108: its slots 2 to 4 are the base's,
 * slot 5 FUN_00c1b340 and slot 6 FUN_00c1b350. Its destructor is its key
 * function (leaf_00bde1c0.cpp): the deleting one FUN_00bde4e0 calls it; the
 * class at 0x16b3e30 (leaf_00ae8570.cpp) derives from it. Its fields are
 * traced where the destructor tears them down: an array of counted
 * references at +0x28 and two of floats at +0x48 and +0x60,
 * each emptied to no capacity first. "AnimationBlend2N" (regs FUN_00bdd2f0
 * 0xbde00c: 0x80 bytes, parent BhvNode; "BhvNode" array of kind 12 at +0x28,
 * "min" +0x40, "max" +0x44, "startRanges" +0x48, "endRanges" +0x60,
 * "motionOp" +0x78), over Object016b9108Kind (the kind cleared before the
 * vptr, 0xbdd1e8). */
class Object016b78f0 : public Object016b9108Kind /* derived name */
{
  public:
    /* inlined in the creators FUN_00bdd0d0 (0xbdd1dd to 0xbdd2ad) and
     * FUN_00ae8350: each array with its lock word cleared after its heap
     * index, then the kind and the defaults in the body */
    Object016b78f0(const Name &name) : Object016b9108Kind(name)
    {
        kind = 0x27;
        min = -1.0f;
        max = -1.0f;
        motionOp = 0;
    }

    virtual ~Object016b78f0();
    virtual void slot5(); /* derived name; FUN_00c1b340, not traced */
    virtual void slot6(); /* derived name; FUN_00c1b350, not traced */

    /* derived name: how far the value lies from the one child to the other,
     * 0 to 1: on the way up from the start of the first's range to its end
     * (to the next one's start where the end is below 0), on the way down
     * inside the first's range alone (0x586296..0x586331, the same in
     * FUN_00c0c0b0, 0xc0c4b6..0xc0c557); the start is read before the end is
     * picked and the value after it (0x5862c0, 0x58630f; 0xc0c4e0, 0xc0c535) */
    float share(const BlendValue016b78f0 &at) const
    {
        const int from = at.from, to = at.to;
        if (to < 0)
            return 0.0f;
        if (from < to) {
            const float start = startRanges.at(from);
            const float end = endRanges.at(from) < 0.0f ? startRanges.at(to) : endRanges.at(from);
            return between(at.value, start, end);
        }
        if (from > to) {
            const float start = startRanges.at(from);
            const float end = endRanges.at(from);
            return between(at.value, start, end);
        }
        return 0.0f;
    }

  private:
    /* derived name: where a value lies between two others, 0 to 1 */
    static float between(float value, float start, float end)
    {
        const float share = (value - start) / (end - start);
        return share < 0.0f ? 0.0f : (share < 1.0f ? share : 1.0f);
    }

    Array01343a80<Ref00503fb0<Object016b9108>> array28; /* +0x28 */
    float min;                                          /* +0x40 */
    float max;                                          /* +0x44 */
    Array01343a80<float> startRanges;                   /* +0x48 */
    Array01343a80<float> endRanges;                     /* +0x60 */
    int motionOp;                                       /* +0x78 */
};

#endif
