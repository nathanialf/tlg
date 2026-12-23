/* src/include/tlg_game_owner00f707b0.h: the owner of the objects of 43
 * classes over Object00c1b7f0 (their counted reference at +0x1b8), as far as
 * the destructors of the classes that make them (FUN_00f707b0 and its 42
 * copies) read it (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OWNER00F707B0_H
#define TLG_GAME_OWNER00F707B0_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_pose0145a690.h"

/* derived names: a component (the one a group's node gives the context of
 * slot 5, Context016b4560::component670) with an array of counted
 * references at +0xc0 (the block at +0xc0, the count at +0xc8) to the
 * objects it owns, and after it the array of the objects made for it under
 * their makers' names (FUN_00fc5680: `lea rbx, [r12+0xd8]` handed to the
 * push FUN_00f516f0) */
/* derived names: a pose an owner's record holds: its joints, 0x40 bytes
 * each, from +0x10 (FUN_010ff2a0: `mov rcx, [rax+0x348]; add rcx, 0x10`,
 * then the joint at `index << 6`). The first 16 bytes are not traced. */
struct Pose00f707b0 { /* derived name */
    u8 unknown0[0x10];
    Entry00c14000 joints[1]; /* +0x10: as many as the rig has */
};

/* derived names: an element of the owner's array at +0xf8, 0xa8 bytes
 * (FUN_010ff2a0 reads the sixth at +0x348), its pose at +0x0; the rest is
 * not traced */
struct Record00f707b0 { /* derived name */
    Pose00f707b0 *pose; /* +0x0 */
    u8 unknown8[0xa0];
};

/* derived names: the values of a rate, 0x1c bytes, value-initialised by
 * the rate's constructor (FUN_010e9860: the 0x1c bytes cleared in one
 * piece, two overlapping 16-byte stores, before the rate is started) */
struct RateValues00f707b0 { /* derived name */
    int on;                 /* +0x0: whether the rate is on (FUN_014753f0) */
    int state;              /* +0x4: 0, 1 or 2 from a rig's mode (FUN_013d5f10) */
    int active;             /* +0x8 */
    int ended;              /* +0xc: whether it went off at this step (FUN_014753f0) */
    int wasOn;              /* +0x10: `on` at the step before (FUN_014753f0) */
    float period;           /* +0x14 */
    float rate;             /* +0x18 */
};

/* derived names: a rate the owner keeps under a name, 0x24 bytes
 * (FUN_010e9860: `mov edi, 0x24` before operator new; the values cleared,
 * the Name copied to +0x1c and the int at +0x20 cleared, then the rate
 * started: 1 at +0x8, 0 at +0x10, 1/30 and 30.0f at +0x14 and +0x18, the
 * stores a found rate gets too) */
struct Rate00f707b0 { /* derived name */

    explicit Rate00f707b0(const Name &name) : values(), name(name), unknown20(0)
    {
        start();
    }

    void start() /* derived name */
    {
        values.active = 1;
        values.wasOn = 0;
        values.period = 1.0f / 30.0f;
        values.rate = 30.0f;
    }

    RateValues00f707b0 values; /* +0x0 */
    Name name;                 /* +0x1c */
    int unknown20;             /* +0x20 */
};

/* derived names: what the owner's pointer at +0x188 points to: two ints
 * at +0xaf28 and +0xaf2c (FUN_010e9860 tests the first and sets the second);
 * the rest is not traced */
struct Waiter010e9860 { /* derived name */
    u8 unknown0[0xaf28];
    int unknownaf28; /* +0xaf28 */
    int unknownaf2c; /* +0xaf2c */
};

class Owner00f707b0 : public Object01343880 /* derived name */
{
  private:
    u8 unknown34[0x7c];

  public:
    int unknownb0; /* +0xb0: tested by FUN_010e9860 */

  private:
    u8 unknownb4[0x4];

  public:
    void *unknownb8;                                 /* +0xb8 */
    Array05943280<Ref00503fb0<Object016b9108>> held; /* +0xc0 */
    Registry00f516f0 registry;                       /* +0xd8 */

    /* the object made for it under `name`, or null (owner00f707b0.cpp) */
    Object00c1b7f0 *object(unsigned name) const; /* derived name */

    /* the rate kept under `name`, or null (the count read signed:
     * `movsxd rcx, [rax+0x178]; test rcx, rcx; jle` at 0x10e9fa1) */
    Rate00f707b0 *findRate(const Name &name) const /* derived name */
    {
        const int count = rates.size();
        for (int i = 0; i < count; ++i)
            if (rates.at(i)->name == name)
                return rates.at(i);
        return 0;
    }

    /* the same, or the default rate at +0x148 */
    Rate00f707b0 *rateOf(const Name &name) /* derived name */
    {
        Rate00f707b0 *found = findRate(name);
        if (!found)
            found = &defaultRate;
        return found;
    }

    /* the rate under the name started, made and appended when there is none */
    void startRate(Name name) /* derived name */
    {
        Rate00f707b0 *rate = findRate(name);
        if (rate)
            rate->start();
        else
            rates.push(new Rate00f707b0(name));
    }

    /* the joints of the pose of record `index`, or null when there are not
     * that many records (FUN_010ff2a0: `cmp dword [rax+0x100], 6; jb` to
     * a null base, read again for each use) */
    Entry00c14000 *joints(unsigned index) const /* derived name */
    {
        return index < records.size() ? records.at(index).pose->joints : 0;
    }

    /* joint `index` of the pose of record `pose`, over that null base when
     * there is no such record (the joint's offset added after the lookup's
     * join: `movsxd rax, edx; shl rax, 6` there at 0x10ff2de) */
    Entry00c14000 *joint(unsigned pose, int index) const /* derived name */
    {
        return joints(pose) + index;
    }

  private:
    u8 unknownf0[0x8];

  public:
    Array05943280<Record00f707b0> records; /* +0xf8 */

  private:
    u8 unknown110[0x38];
    Rate00f707b0 defaultRate; /* +0x148 */

  public:
    Array05943280<Rate00f707b0 *> rates; /* +0x170 */
    Waiter010e9860 *unknown188;          /* +0x188 */
};

#endif
