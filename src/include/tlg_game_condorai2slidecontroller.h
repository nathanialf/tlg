/* src/include/tlg_game_condorai2slidecontroller.h: the condor's slide
 * controller (game region; docs/TARGETS.md): the registered class
 * "CondorAi2SlideController" (type 0x57cfea0, 0x90 bytes, registered at
 * 0x2567c3 with "lockNextSlide" +0x3c, "buildStraight" +0x40 and
 * "buildStraightGoal" +0x50), which the condor holds by a counted
 * reference at +0x6c0. */
#ifndef TLG_GAME_CONDORAI2SLIDECONTROLLER_H
#define TLG_GAME_CONDORAI2SLIDECONTROLLER_H

#include "tlg_game_array.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the 0x30-byte entry FUN_00371830 appends: two 16-byte
 * aligned points copied lane by lane, an int and a float; the block asked
 * for with alignment 16 */
struct Entry00371830 { /* derived name */

    Entry00371830(Float4A from_, Float4A to_, int index_, float value_)
        : from(from_), to(to_), index(index_), value(value_)
    {
    }

    Float4A from; /* +0x0 */
    Float4A to;   /* +0x10 */
    int index;    /* +0x20 */
    float value;  /* +0x24 */
};

/* the object the script's "CondorSlideSpaceCheck" (FUN_00335e80) hands two
 * points, an int and a float: its entries at +0x60 */
class CondorAi2SlideController : public Counted00c14bc0
{
  public:
    void add(const Float4A &from, const Float4A &to, int index, float value); /* derived name */

    /* derived name: the state put back. In line in FUN_00301810 (0x301844 to
     * 0x30186a), its one site (inferred to be a member as the condor's other
     * parts' resets are) */
    void reset()
    {
        unknown24 = 0;
        unknown28 = 1;
        for (int i = 0; i < 4; ++i)
            unknown2c[i] = 0;
        lockNextSlide = 0;
        buildStraight = 0;
        buildStraightGoal = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

  private:
    u8 unknownc[0x18];
    int unknown24;    /* +0x24: 0 from reset(); not traced */
    int unknown28;    /* +0x28: 1 from reset(); not traced */
    int unknown2c[4]; /* +0x2c: cleared by reset(); not traced */

  public:
    int lockNextSlide; /* +0x3c */
    int buildStraight; /* +0x40 */

  private:
    u8 unknown44[0xc];

  public:
    Float4A buildStraightGoal;            /* +0x50 */
    Array05943280<Entry00371830> entries; /* +0x60 (derived name) */
};

#endif
