/* src/include/tlg_game_part016a9a38_388.h: the part at +0x388 of the soldier's
 * component (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PART016A9A38_388_H
#define TLG_GAME_PART016A9A38_388_H

#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the object kept at +0x388 of Object016a9a38, 0x60 bytes
 * (`mov edi, 0x60` before operator new in FUN_0042dd90), set by that
 * constructor (an aligned 16-byte store of zero at +0x0, the floats from
 * +0x10 in one 32-byte store); freed by its destructor with operator delete
 * alone. FUN_00abfac0 reads it (0xabfb36 to 0xabfbc9): the time at +0x18
 * against a limit made of the one at +0x20 and the weight at +0x38, asked
 * while +0x40 is set or +0x3c counts, its answer kept at +0x44 */
struct Part016a9a38_388 { /* derived name */

    Part016a9a38_388()
    {
        reset();
        unknown58 = -1;
    }

    /* every field but +0x58 set again, in the base's order (the stores
     * before and after each run of zeros keep the runs apart: one 13-byte
     * fill from +0x48 and one 16-byte store at +0x0, the rest single
     * stores): in line in the constructor and in FUN_00463a90 (0x463b09 to
     * 0x463b7b), which does it once the condor is no target any more */
    void reset() /* derived name */
    {
        unknown42 = false;
        unknown41 = false;
        unknown40 = false;
        unknown3c = 0;
        unknown30 = -HUGE_VALF;
        unknown34 = 0;
        unknown10 = -HUGE_VALF;
        unknown14 = HUGE_VALF;
        unknown18 = HUGE_VALF;
        unknown1c = 0.5f;
        unknown20 = 1.5f;
        unknown24 = 0.0f;
        unknown28 = 0.0f;
        unknown2c = 0.0f;
        unknown45 = false;
        unknown43 = false;
        unknown48 = 0;
        unknown4c = 0;
        unknown50 = 0.0f;
        unknown54 = 0;
        unknown5c = -1;
        unknown38 = 0.0f;
        unknown44 = false;
        unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    Float4A unknown0; /* +0x0: the condor's point nearest the soldier (FUN_004b3310) */
    float unknown10;  /* +0x10: when it was last close to the condor's neck, a tenth on */
    float unknown14;  /* +0x14: the point's distance as FUN_004b3310 answers it */
    float unknown18;  /* +0x18: the point's distance from the soldier over the ground */
    float unknown1c;  /* +0x1c: the near limit */
    float unknown20;  /* +0x20: the far limit */
    float unknown24;  /* +0x24: a time up from 0, or down past half the segment (0x464181) */
    float unknown28;  /* +0x28: lowered, to 0 at least (FUN_00ad0280) */
    float unknown2c;  /* +0x2c */
    float unknown30;  /* +0x30 */
    int unknown34;    /* +0x34 */
    float unknown38;  /* +0x38: the point's place along its segment, 0 to 1, 1 less on the second */
    int unknown3c;    /* +0x3c: -1, 1, or 2 and 3 within the far and the near limit */
    bool unknown40;   /* +0x40: a byte (0xabfb3d); cleared with the next (0x42e2e3) */
    bool unknown41;   /* +0x41: set while the condor is the target */
    bool unknown42;   /* +0x42: whether the target is shown */
    bool unknown43;   /* +0x43: within the far limit (0x464892) */
    bool unknown44;   /* +0x44: a comparison's answer (0xabfbc6) */
    bool unknown45;   /* +0x45 */
    int unknown48;    /* +0x48: a state, 0 to 3 */
    int unknown4c;    /* +0x4c: 0; 1 within 16 of the shown condor; 2 once no more */
    float unknown50;  /* +0x50: the time in the state at +0x48 */
    u8 unknown54;     /* +0x54: whether the far limit is 1.5 or more, as last posted */
    int unknown58;    /* +0x58 */
    int unknown5c;    /* +0x5c */
};

static_assert(sizeof(Part016a9a38_388) == 0x60, "Part016a9a38_388");

/* from one limit to another by the square of a weight from 0 to 1, for the part's limits: 1 to 2
 * (0x4642e2) and 6 to 10 (0x464acb) in FUN_00463a90, 4 to 22 in FUN_00abfac0 (0xabfba4) */
static inline float easeIn(float from, float to, float weight) /* derived name */
{
    return from + (to - from) * weight * weight;
}

#endif
