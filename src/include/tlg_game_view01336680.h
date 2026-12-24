/* src/include/tlg_game_view01336680.h: the owner of a view (the frame object,
 * tlg_game_object00d25a10.h) and the list of the objects whose records are
 * handed to the view's holder at +0x31e30 (game region; docs/TARGETS.md). Every name here is derived.
 * Moved out of leaf_01336680.cpp, its object code unchanged. */
#ifndef TLG_GAME_VIEW01336680_H
#define TLG_GAME_VIEW01336680_H

#include <stddef.h>

#include "tlg_game_array01343a80.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_object00c20c00.h"
#include "tlg_game_object00d25a10.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b9108.h"

/* derived names: the counted object at +0x90 of the game's record
 * (Object016a7650: its destructor releases it with the other references):
 * every Object00214e10, put in by its constructor (0x214c5c) and taken out
 * by its destructor (0x2151ff) under the lock at +0xc, and handed to the
 * view by FUN_01336680. It is the class whose vtable is at 0x16a77f0
 * (config/vtables.derived.base.txt): the game's start makes its 0x28 bytes in
 * line, the array with its heap's index at +0x20 and a lock of its own at
 * +0x24 (0x1d7c74 to 0x1d7cd3). The destructor is the class's key function
 * (leaf_00217450.cpp) */
class Object00217450 : public Counted00c14bc0 /* derived name */
{
  public:
    Object00217450() {}

    virtual ~Object00217450();

    Lock059458a4 lock;                       /* +0xc */
    Array01343a80<Object00214e10 *> objects; /* +0x10 */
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
struct Owner01336680 : Object016b9108 { /* derived name: made by the types' registry (0x1d6e64) */
    float time24;         /* +0x24: the step time the delayed tasks hand on (0x133970d) */
    Object00d25a10 *view; /* +0x28 */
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

static_assert(offsetof(Object00217450, objects) == 0x10 && offsetof(Owner01336680, view) == 0x28 &&
                  offsetof(Owner01336680, flags) == 0x134,
              "Object00217450::objects, Owner01336680::flags");

#endif
