#ifndef TLG_GAME_STEP00FB5C50_H
#define TLG_GAME_STEP00FB5C50_H

#include "tlg_types.h"
#include "tlg_game_blend0147b1d0.h"
#include "tlg_game_node.h"

/* What the step of a state object reads (tlg_game_stepper00fb5c50.h): the
 * context (Object016d4b58, Object016d7498) holds an array of records of
 * 0x140 bytes, one for each side, each a blend (FUN_00fa5620 hands the record itself to
 * FUN_013df3c0, 0xfa57cf) with a count at +0x10 and a value at +0x90. The
 * classes are not traced beyond these members. derived names. */
struct StepRecord00fb5c50 : Blend0147b1d0 {
    float value; /* +0x90 */
    u8 unknown94[0xac];
};

/* the state follows the records of the two sides: 0 or 3 becomes 1 while
 * either holds a count, 1 or 2 becomes 3 when neither does. derived name */
static inline void followRecords(int &state, const StepRecord00fb5c50 *records)
{
    if (records[0].count != 0 || records[1].count != 0) {
        if (state == 0 || state == 3)
            state = 1;
    } else {
        if (state == 1 || state == 2)
            state = 3;
    }
}

/* the object whose values the context's levels follow: floats at +0x1bc,
 * +0x1c4 and +0x1cc (FUN_013e21c0). derived name */
class StepTarget00fb5c50 : public Object016b9108
{
  public:
    u8 unknown24[0x198];
    float unknown1bc; /* +0x1bc */
    u8 unknown1c0[0x4];
    float unknown1c4; /* +0x1c4 */
    u8 unknown1c8[0x4];
    float unknown1cc; /* +0x1cc */
    u8 unknown1d0[0x4c];
    float unknown21c; /* +0x21c (FUN_00fa5620, 0xfa63e3) */
};

/* the holder of the target. derived name */
struct StepHolder00fb5c50 {
    /* the target, read under a reference of its own (the count raised, then
     * dropped once the pointer is taken: 0x13e2200); defined out of line
     * (stepholder00fb5c50_target.cpp) */
    StepTarget00fb5c50 *target() const;

    u8 unknown0[0x160];
    Ref00503fb0<StepTarget00fb5c50> target160; /* +0x160 */
};

#endif
