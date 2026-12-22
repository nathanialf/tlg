#ifndef TLG_GAME_STEP00FB5C50_H
#define TLG_GAME_STEP00FB5C50_H

#include "tlg_types.h"
#include "tlg_game_node.h"

/* The step of a state object, slot 7 of four vtables (0x16ca660,
 * 0x16ca6b8, 0x16ca710, 0x16caaf0: FUN_00fb5c50, FUN_00fb5cf0, FUN_00fb5d90,
 * FUN_01246fd0), and what it reads: the context's input holds two records
 * of 0x140 bytes, each with a count at +0x10 and a value at +0x90. The
 * classes are not traced beyond these members. derived names. */
struct StepRecord00fb5c50 {
    u8 unknown0[0x10];
    int count; /* +0x10 */
    u8 unknown14[0x7c];
    float value; /* +0x90 */
    u8 unknown94[0xac];
};

struct StepInput00fb5c50 {
    StepRecord00fb5c50 records[2]; /* +0x0, +0x140 */
};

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
};

/* the holder of the target. derived name */
struct StepHolder00fb5c50 {
    /* the target, read under a reference of its own (the count raised, then
     * dropped once the pointer is taken: 0x13e2200); defined out of line
     * (stepholder00fb5c50_target.cpp) */
    StepTarget00fb5c50 *target() const;

    u8 unknown0[0x160];
    AtomicRef0045c470<StepTarget00fb5c50> target160; /* +0x160 */
};

/* the faded values: two floats for each value of the target, the value as
 * it was and as it is faded, at half the value's offset in the target.
 * derived name */
struct StepTable00fb5c50 {
    float *values; /* +0x0 */
};

struct StepContext00fb5c50 {
    u8 unknown0[8];
    StepInput00fb5c50 *input; /* +0x8 */
    u8 unknown10[0x58];
    StepTable00fb5c50 *table68; /* +0x68 */
    u8 unknown70[0x200];
    float time270; /* +0x270: the fade's time, from 0 to 1 */
    u8 unknown274[0x664];
    StepHolder00fb5c50 *holder8d8; /* +0x8d8 */
};

/* the object a stepper belongs to, as the stepper holds it: each family of
 * steppers reads the context of its own kind of owner (FUN_013e2e70 at
 * +0x2f0, FUN_0147dd00 at +0x2d0). Not traced beyond that. derived names */
struct StepOwnerBase00fb5c50 {};

/* the owner whose context the slot 4 of FUN_013e2e70 and FUN_013e2f20 steps
 * with. derived name */
struct StepOwner00fb5c50 : StepOwnerBase00fb5c50 {
    u8 unknown0[0x2f0];
    StepContext00fb5c50 context; /* +0x2f0 */
};

/* the owner of the steppers whose step calls FUN_01245b60 (FUN_01246fd0,
 * FUN_0147dd00): its context is at +0x2d0. derived name */
struct StepOwner01245b60 : StepOwnerBase00fb5c50 {
    u8 unknown0[0x2d0];
    StepContext00fb5c50 context; /* +0x2d0 */
};

struct StepModel01246b00; /* derived name: leaf_01246b00.cpp */

class Stepper00fb5c50
{
  public:
    virtual void slot0();                           /* derived name; not traced */
    virtual void slot1();                           /* derived name; not traced */
    virtual void slot2();                           /* derived name; not traced */
    virtual void slot3();                           /* derived name; not traced */
    virtual void slot4();                           /* derived name; not traced */
    virtual void slot5();                           /* derived name; not traced */
    virtual void slot6();                           /* derived name; not traced */
    virtual int step(StepContext00fb5c50 *context); /* derived name; slot 7 */
    virtual float
    level(StepContext00fb5c50 *context); /* derived name; slot 8: FUN_013e2080 and its copies */

    /* the state follows the input: 0 or 3 becomes 1 while either record
     * holds a count, 1 or 2 becomes 3 when neither does. derived name */
    void follow(const StepInput00fb5c50 *input)
    {
        if (input->records[0].count != 0 || input->records[1].count != 0) {
            if (state == 0 || state == 3)
                state = 1;
        } else {
            if (state == 1 || state == 2)
                state = 3;
        }
    }

    /* the context of the owner, read as the owner the caller's family
     * belongs to. derived name */
    template <class Owner> StepContext00fb5c50 *contextOf() const
    {
        return &static_cast<Owner *>(owner)->context;
    }

    StepOwnerBase00fb5c50 *owner; /* +0x8 */
    StepModel01246b00 *model10;   /* +0x10: the model whose vertex map FUN_01246b00 reads */
    u8 unknown18[0x40];
    int state; /* +0x58 */
    u8 unknown5c[4];
    float unknown60; /* +0x60: the level at the last step */
};

#endif
