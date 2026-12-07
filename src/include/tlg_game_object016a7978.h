/* src/include/tlg_game_object016a7978.h: the class whose vtable is at 0x16a7978
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A7978_H
#define TLG_GAME_OBJECT016A7978_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"

/* derived names: one 0xe0-byte entry of the array at +0x558 of the object:
 * a name at +0x0, a reference another thread may replace at +0x8 (a node
 * FUN_00c57220 takes) and a counted reference at +0xb8. Its destructor is a
 * function of its own (0x1347ab0, leaf_00231020.cpp): the reference at
 * +0xb8 released, then the one at +0x8, then the name. The rest is not
 * traced. */
struct Entry00231020 {                      /* derived name */
    Name name;                              /* +0x0 */
    AtomicRef0045c470<Object016b85e0> node; /* +0x8 */
    u8 unknown10[0xa8];
    Ref00503fb0<Object016b9108> unknownb8; /* +0xb8 */
    u8 unknownc0[0x20];
};

/* derived names: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016a7978 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16a7978
 * (config/vtables.derived.base.txt, stored by FUN_0022f260 FUN_0022fd60), 0x670 bytes
 * (`mov edi, 0x670` before operator new in its creator FUN_00228d90),
 * derived from Object016b9108 (its creator leaves the type's record for
 * that constructor; its destructor FUN_0022fd60 ends in the root's body).
 * Its constructor FUN_0022f260 is not written; the fields are typed from
 * the destructor and from FUN_00231020, which reads the entries. */
class Object016a7978 : public Object016b9108 /* derived name */
{
  public:
    Object016a7978(const Name &name); /* FUN_0022f260 */
    virtual ~Object016a7978();        /* FUN_0022fd60 */

    Name name24; /* +0x24 */
    /* +0x28: the name of the SimpleAi2Ext object FUN_002307d0 hands
     * FUN_00230ed0 */
    Name name28;
    Name name2c;     /* +0x2c */
    int unknown30;   /* +0x30: 0 from FUN_002307d0 */
    float unknown34; /* +0x34: -1 from FUN_002307d0 */
    int unknown38;   /* +0x38: 0 from FUN_002307d0 */
    int unknown3c;   /* +0x3c: 0 from FUN_002307d0 */
    u8 unknown40[0x30];
    float unknown70; /* +0x70: -1 from FUN_002307d0 */
    int unknown74;   /* +0x74: -1 from FUN_002307d0 */
    u8 unknown78[0x48];
    void *unknownc0; /* +0xc0: null from FUN_002307d0 (a quadword store) */
    u8 unknownc8[0x10];
    Ref00503fb0<Object016b9108> heldd8; /* +0xd8 */
    void *unknowne0;                    /* +0xe0: null from FUN_002307d0 (a quadword store) */
    u8 unknowne8[0x8];
    /* +0xf0: a node whose Light child, and that child's, FUN_002307d0
     * switches off */
    Ref00503fb0<Object016b85e0> heldf0;
    int unknownf8; /* +0xf8: 0 from FUN_002307d0 when +0xf0 holds a node */
    u8 unknownfc[0x4];
    Ref00503fb0<Object016b9108> held100; /* +0x100 */
    /* +0x108: a component; FUN_002307d0 sets bit 0 of its flags at +0x5c */
    Ref00503fb0<GameObjectExt> held108;
    int unknown110; /* +0x110: 0 from FUN_002307d0 */
    u8 unknown114[0x40c];
    void *unknown520; /* +0x520: null from FUN_002307d0 (a quadword store) */
    u8 unknown528[0x4];
    int unknown52c;                      /* +0x52c: set by FUN_002359b0, cleared by FUN_00230ed0 */
    Ref00503fb0<Object016b9108> held530; /* +0x530 */
    Ref00503fb0<Object016b9108> held538; /* +0x538 */
    Ref00503fb0<Object016b9108> held540; /* +0x540 */
    u8 unknown548[0xc];
    int unknown554;                       /* +0x554: 0 from FUN_002307d0 */
    Array05943280<Entry00231020> entries; /* +0x558 */
    u8 unknown570[0x8];
    Ref00503fb0<Object016b9108> held578; /* +0x578 */
    Ref00503fb0<Object016b9108> held580; /* +0x580 */
    Ref00503fb0<Object016b9108> held588; /* +0x588 */
    u8 unknown590[0x10];
    Object0134f620 refs5a0;              /* +0x5a0 */
    Object0134f620 refs5b8;              /* +0x5b8 */
    Ref00503fb0<Object016b9108> held5d0; /* +0x5d0 */
    Ref00503fb0<Object016b9108> held5d8; /* +0x5d8 */
    u8 unknown5e0[0x80];
    PoolRef01343090<Pool016a7978> pool660; /* +0x660 */
    u8 unknown668[0x8];
};

static_assert(offsetof(Object016a7978, unknown70) == 0x70 &&
                  offsetof(Object016a7978, unknownc0) == 0xc0 &&
                  offsetof(Object016a7978, heldf0) == 0xf0 &&
                  offsetof(Object016a7978, unknown110) == 0x110 &&
                  offsetof(Object016a7978, unknown520) == 0x520 &&
                  offsetof(Object016a7978, unknown52c) == 0x52c &&
                  offsetof(Object016a7978, unknown554) == 0x554 &&
                  offsetof(Object016a7978, entries) == 0x558,
              "Object016a7978");

class Object002359b0; /* tlg_game_object002359b0.h */

/* derived names: the owner's state reset (leaf_002307d0.cpp) and the two
 * functions it calls: FUN_00230b40 (not written) and FUN_00230ed0
 * (leaf_002359b0.cpp) */
void FUN_002307d0(Object016a7978 *self);                          /* derived name */
void FUN_00230b40(Object016a7978 *self);                          /* derived name */
void FUN_00230ed0(Object016a7978 *owner, Object002359b0 *object); /* derived name */

#endif
