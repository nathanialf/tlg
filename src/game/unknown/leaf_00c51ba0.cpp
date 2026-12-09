/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_libc.h"

#include "tlg_game_object016b9108.h"
#include "tlg_game_speed.h"

/* derived names: a slot of the two unnamed vtables around 0x16b9d78 and
 * 0x16c8158 (a large class, 0xe84 bytes at least): its two parts at +0x98
 * and +0xa0 handed the rate at +0x19c (FUN_00c66390) and the block at
 * +0x220 (FUN_00c66d90); the masks at +0xe7c and +0xe80 name, bit by bit,
 * the ids 0xbe to 0xcf to switch on and off through slot 11. The parts'
 * classes and the holders at +0xe8 and +0x110 are not traced. */
struct Part00c66390; /* derived name */

struct Block00c66d90 /* derived name: +0x220 to +0xe7c, not traced */
{
    u8 unknown0[0xc5c];
};

void FUN_00c66390(Part00c66390 *part, float rate);           /* derived name */
void FUN_00c66d90(Part00c66390 *part, Block00c66d90 *block); /* derived name */

/* derived names: the rate setFrameTimes smooths (the object at +0xb0); the
 * rest is not traced */
struct Rate00c51940 { /* derived name */
    u8 unknown0[0x39c];
    float rate39c;     /* +0x39c */
    float smoothed3a0; /* +0x3a0 */
    float delta3a4;    /* +0x3a4 */
    float kept3a8;     /* +0x3a8 */
};

struct Holder00c51ba0 /* derived name: the holder at +0x110 */
{
    u8 unknown0[0x44];
    int state44; /* +0x44: 3 for an inactive one */
};

struct Owner00c51ba0 /* derived name: the object at +0xe8 */
{
    u8 unknown0[0x6c];
    u8 flags6c; /* +0x6c: bit 3, active */
};

class Object00c51ba0 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5();                       /* derived name; not traced */
    virtual void slot6();                       /* derived name; not traced */
    virtual void slot7();                       /* derived name; not traced */
    virtual void slot8();                       /* derived name; not traced */
    virtual void slot9();                       /* derived name; not traced */
    virtual void slot10();                      /* derived name; not traced */
    virtual void setSwitch(int id, bool value); /* derived name: slot 11 */

    void update(); /* derived name: FUN_00c51ba0 */
    /* derived name: slot 25 (FUN_00c51940): the frame's time and step
     * stored, the step made from the second kept within 0.8 and 1.25 of it
     * and under the limit, the rate at +0xb0 smoothed */
    void setFrameTimes(float time, float step);

    u8 unknown24[0x74];
    Part00c66390 *part98; /* +0x98 */
    Part00c66390 *partA0; /* +0xa0 */
    u8 unknownA8[0x8];
    Rate00c51940 *rateB0; /* +0xb0 */
    u8 unknownB8[0x30];
    Owner00c51ba0 *ownerE8; /* +0xe8 */
    u8 unknownF0[0x20];
    Holder00c51ba0 *holder110; /* +0x110 */
    u8 unknown118[0x70];
    float limit188;    /* +0x188 */
    float time18c;     /* +0x18c */
    float step190;     /* +0x190 */
    float step194;     /* +0x194 */
    float scaled198;   /* +0x198 */
    float rate19c;     /* +0x19c */
    float previous1a0; /* +0x1a0 */
    float drift1a4;    /* +0x1a4 */
    u8 unknown1a8[0x8];
    float scale1b0; /* +0x1b0 */
    float scale1b4; /* +0x1b4 */
    float speed1b8; /* +0x1b8: the speed tlg_game_speed.h's four make */
    int paused1bc;  /* +0x1bc */
    int paused1c0;  /* +0x1c0 */
    u8 unknown1c4[0x30];
    int active1f4; /* +0x1f4 */
    u8 unknown1f8[0x28];
    Block00c66d90 block220; /* +0x220 */
    unsigned on;            /* +0xe7c: the ids switched on, bit 0 for 0xbe */
    unsigned off;           /* +0xe80: the ids switched off */
};

/* derived name: active while the holder is in a state other than 3, else
 * as the owner's bit 3 says (no owner: not); the parts updated; then each
 * id 0xbe to 0xcf switched on and off as the masks say */
void Object00c51ba0::update()
{
    Block00c66d90 *block = &block220;
    active1f4 = (holder110 && holder110->state44 != 3) || (ownerE8 && (ownerE8->flags6c & 8));
    FUN_00c66390(part98, rate19c);
    FUN_00c66d90(part98, block);
    FUN_00c66390(partA0, rate19c);
    FUN_00c66d90(partA0, block);
    const unsigned switchOn = on;
    const unsigned switchOff = off;
    for (unsigned id = 0xbe, bit = 1; id < 0xd0; ++id, bit <<= 1) {
        if (switchOn & bit)
            setSwitch(id, true);
        if (switchOff & bit)
            setSwitch(id, false);
    }
}

/* derived names: the step kept within 0.8 and 1.25 of the frame's, drifted
 * by +0x1a4, under the limit; nothing while paused or flagged; then the
 * rate at +0xb0 smoothed toward the game's, snapped to 1/30 when near it,
 * and the drift corrected by the rate made */
// NONMATCHING: 96/105 single-unit, the same 604 bytes: all but the load of +0x1c0, which
// the base schedules before the clamp's last cmov (here after it, before its test).
// Round 1700E (4 compiles, 1 machine dump): the order is made before register allocation (the
// word is in edx in the base because the two addresses of the choice hold rax and rcx when it is
// loaded; block-local ranges are assigned in the order they start). Measured: the word read into
// a local before the clamp's statement gives the base's tail (`test` before `vminss`, the store
// after it) but loads it before the addresses (eax; the addresses rcx, rdx), at the top of the
// function or after the two stores alike; with the three operands as named locals and the read
// after them the load stands exactly where the base has it (after the three stores of the
// operands, before the first cmov), but named locals bring the stack check (lifetime markers).
// So the base reads +0x1c0 AFTER the clamp's three temporaries are stored and BEFORE the clamp's
// body: in C++ that is a further argument evaluated with them (the clamp and the paused word
// handed to one inline function), not a statement. That function is not identified.
void Object00c51ba0::setFrameTimes(float time, float step)
{
    time18c = time;
    step190 = step;
    const float kept =
        std::min(clampTo(step * (drift1a4 * 2.0f) + step, step * 0.8f, step * 1.25f), limit188);
    paused1bc = paused1c0;
    step194 = kept * scale1b0;
    const float made = paused1c0 || flags ? 0.0f : step194;
    previous1a0 = rate19c;
    scaled198 = made * scale1b4;
    rate19c = made * speed1b8;
    if (rateB0) {
        Rate00c51940 *rate = rateB0;
        float target = D_5938c40->rate19c;
        if (target < 0.00001f) {
            if (rate->smoothed3a0 > 0.0f)
                rate->kept3a8 = rate->smoothed3a0;
            rate->rate39c = 0.0f;
            rate->smoothed3a0 = 0.0f;
            rate19c = 0.0f;
        } else {
            if (rate->smoothed3a0 == 0.0f)
                rate->smoothed3a0 = rate->kept3a8;
            if (target > 0.0316666667f && target < 0.035f)
                target = 0.0333333333f;
            const float delta = (target - rate->smoothed3a0) * 0.83333337f + rate->delta3a4;
            rate->delta3a4 = delta * 0.73469388f;
            rate->smoothed3a0 = delta * 0.024489798f + rate->smoothed3a0;
            rate->rate39c = floorf(rate->smoothed3a0 * 360.0f + 0.1f) * 0.0027777778f;
            rate19c = rate->rate39c;
        }
    }
    if (rate19c > 0.0f && step190 < 0.3f)
        drift1a4 = clampTo(step190 * scale1b0 * speed1b8 + (drift1a4 - rate19c), -1.0f, 1.0f);
}
