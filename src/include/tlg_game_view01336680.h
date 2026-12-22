/* src/include/tlg_game_view01336680.h: the view whose holder at +0x31e30
 * FUN_00c20c00 is handed, how it is picked, and the counted object handed
 * to it (game region; docs/TARGETS.md). Every name here is derived.
 * Moved out of leaf_01336680.cpp, its object code unchanged. */
#ifndef TLG_GAME_VIEW01336680_H
#define TLG_GAME_VIEW01336680_H

#include <stddef.h>

#include "tlg_game_object00c20c00.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_record00217500.h"

/* View01336680: tlg_game_object01388080.h (Object05938c40's views) */

/* derived names: a counted object with a reference at +0x10 and the
 * records at +0x30 (FUN_00a00010 sets both); FUN_01336680 hands it on
 * while it holds records */
struct Record01336680 : Counted00c238c0 { /* derived name */
    u8 unknownc[0x4];
    /* +0x10: set from an object of a class over the counted base (the
     * argument compared first, `cmp rsi, rbx` at 0xa00094) */
    AtomicRef0045c470<Counted00c14bc0> ref10;
    u8 unknown18[0x18];
    Array05943280<Record00217500> records30; /* +0x30, its count at +0x38 */
};

static_assert(offsetof(Record01336680, ref10) == 0x10 &&
                  offsetof(Record01336680, records30) == 0x30,
              "Record01336680: the reference at +0x10, the records at +0x30");

struct Entry01336680 { /* derived name */
    u8 unknown0[8];
    int unknown8; /* +0x8 */
    u8 unknownc[0x114];
    Record01336680 *record; /* +0x120 */
};

/* the counted object at +0x90 of the game's record (Object016a7650: its
 * destructor releases it with the other references) */
struct List01336680 : Counted00c14bc0 { /* derived name */

    /* the entry at a signed index (`movsxd` under the unsigned counter) */
    Entry01336680 *at(int index) const /* derived name */
    {
        return entries[index];
    }

    Entry01336680 **entries; /* +0x10 */
    u32 count;               /* +0x18 */
};

/* derived names: the objects at +0x88 of the owner below
 * (DelaySensorPostPhysicsTickTask, FUN_01339550): components
 * (Object01343880, the node at +0x28) whose slot 12 takes the step time
 * (`call [rax+0x60]` with xmm0 at 0x133968b), held back by bit 2 of their
 * flags at +0x48; slots 9 to 11 not traced */
class Sensor01339550 : public Object01343880 /* derived name */
{
  public:
    virtual void slot9();            /* derived name; not traced */
    virtual void slot10();           /* derived name; not traced */
    virtual void slot11();           /* derived name; not traced */
    virtual void slot12(float time); /* derived name */

    u8 unknown34[0x14];
    u32 flags48; /* +0x48 */
};

/* derived names: the counted objects at +0x58 of the owner below
 * (DelayAnimPostPhysicsTickTask, FUN_01338b20): components
 * (Object01343880) whose slot 10 takes the step time (`call [rax+0x50]`
 * with xmm0 at 0x1338cfc) while their +0x30 is set; slot 9 not traced */
class Anim01338b20 : public Object01343880 /* derived name */
{
  public:
    virtual void slot9();            /* derived name; not traced */
    virtual void slot10(float time); /* derived name */
};

/* the counted object at +0x98 of the game's record (Object016a7650) */
struct Owner01336680 : Counted00c14bc0 { /* derived name */
    u8 unknownc[0x18];
    float time24;       /* +0x24: the step time the delayed tasks hand on (0x133970d) */
    View01336680 *view; /* +0x28 */
    u8 unknown30[0x8];
    Lock059458a4 lock38; /* +0x38: taken by the delayed tasks (0x1339731) */
    u8 unknown3c[0x1c];
    /* +0x58: the animated components (FUN_01338b20: `mov r15, [r14+0x58]`,
     * the count at +0x60), each a reference, copied for its turn of the
     * loop (the copy tested again at its release, 0x1338cff) */
    Array05943280<Ref00503fb0<Anim01338b20>> anims58;
    u8 unknown70[0x18];
    /* +0x88: the sensors (FUN_01339550: `mov rdx, [r14+0x88]`, the count
     * at +0x90) */
    Array05943280<Sensor01339550 *> sensors88;
    /* +0xa0: the RagdollExt objects (DelayRagdollPostPhysicsTickTask,
     * FUN_013396e0: `mov rdx, [r14+0xa0]` and the count at +0xa8) */
    Array05943280<Object01343880 *> ragdollsa0;
    u8 unknownb8[0x7c];
    u32 flags; /* +0x134 */
    u8 unknown138[0x4];
    /* +0x13c: milliseconds the animation task sleeps under the lock
     * before its loop (FUN_01338b20: `imul ebx, eax, 0x3e8` at 0x1338c2d) */
    unsigned delay13c;
};

static_assert(offsetof(List01336680, entries) == 0x10 && offsetof(Owner01336680, view) == 0x28 &&
                  offsetof(Owner01336680, flags) == 0x134,
              "List01336680::entries, Owner01336680::flags");

#endif
