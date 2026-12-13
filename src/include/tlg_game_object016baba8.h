/* src/include/tlg_game_object016baba8.h: the class whose vtable is at 0x016baba8 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BABA8_H
#define TLG_GAME_OBJECT016BABA8_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_counted00d7f0e0.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"

/* derived names: the objects the second array holds (counted, derived from
 * the root class); not traced. Each array's destructor over its kind is
 * this unit's alone and has one caller, so the link inlines both in the
 * destructor below, as the base shows (no call to 0x134f620 for them) */
class Element268016baba8 : public Object016b9108
{
};

/* derived names: the class whose vtable is at 0x16baba8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00d7dd00
 * and its destructor FUN_00d7e240), derived from Object016b85e0 (its
 * destructor 0xc55550): the base's slots and fields are not traced, so the
 * bytes below the first member here are the base's or this class's. Its
 * own fields are traced where the destructor tears them down (a counted
 * reference at +0x248, two arrays of them at +0x250 and +0x268, another
 * reference at +0x280). */
class Object016baba8 : public Object016b85e0 /* derived name */
{
  public:
    Object016baba8(const Name &name);
    virtual ~Object016baba8();

  private:
    int flags;                              /* +0x238: registered */
    float falloff;                          /* +0x23c: registered */
    int unknown240;                         /* +0x240 */
    int prio;                               /* +0x244: registered */
    Ref00503fb0<Object016b9108> WindBreeze; /* +0x248: registered */
    /* the two arrays with their locks (tlg_game_array01343a80.h): each
     * lock's word a store of its own after the allocator's index (+0x264 at
     * 0xd7dd9b, +0x27c at 0xd7ddd0), as the other emitters' array at +0x268 */
    Array01343a80<Ref00503fb0<Counted00d7f0e0>> WindType;    /* +0x250: registered */
    Array01343a80<Ref00503fb0<Element268016baba8>> array268; /* +0x268 */
    Ref00503fb0<Object016b9108> held280;                     /* +0x280 */
    int debugShow; /* +0x288: registered (kind 0, a 4-byte store) */
};

#endif
