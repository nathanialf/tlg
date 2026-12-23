/* src/include/tlg_game_object016b0ea0.h: one of the 0x100-byte entries of a
 * "ParticleInstanceSet" and what it holds (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B0EA0_H
#define TLG_GAME_OBJECT016B0EA0_H

#include <stddef.h>

#include "tlg_game_array01343a80.h"
#include "tlg_game_holder009530f0.h"
#include "tlg_game_node.h"
#include "tlg_types.h"

/* derived names: the interface FUN_00968d60 calls through (its slot 0, an
 * int answered), a second base of the two classes after it */
class Interface00968d60 /* derived name */
{
  public:
    virtual int update(); /* derived name */
};

/* derived names: an element of an entry's array at +0x48, counted: the
 * interface at +0x10. No other array holds the class: its array's
 * destructor is in line in the entry's (cookbook 6801) */
class Item00968d60 : public Counted00c14bc0, public Interface00968d60 /* derived name */
{
};

/* derived names: the object an entry holds at +0x40: the interface at
 * +0x140 */
class OwnerBase00968d60 : public Counted00c14bc0 /* derived name */
{
  public:
    u8 unknownc[0x134];
};

class Owner00968d60 : public OwnerBase00968d60, public Interface00968d60 /* derived name */
{
};

/* derived names: what an entry takes its instances from: slot 0 answers
 * the int kept at +0xf0 (0x92d843), slot 1 the one at +0x18 (FUN_00968d60),
 * slot 2 is compared with 1 (0x92dc15) */
class Source00968d60 /* derived name */
{
  public:
    virtual int slot0(); /* derived name */
    virtual int value(); /* derived name */
    virtual int slot2(); /* derived name */
    virtual int slot3(); /* derived name; not traced */
    virtual int slot4(); /* derived name; not traced */
};

/* derived names: the class whose vtables are at 0x16b0ec0 and 0x16b0f10
 * (config/vtables.derived.base.txt): the source of an entry that has none,
 * one for all of them (0x5821028). It answers constants: 0, 0, 1, 1, 0 in
 * the slots after the counted base's, and the same through the second
 * vtable's (FUN_0092dd40 to FUN_0092dd80 and FUN_0092dcf0 to FUN_0092dd30,
 * each in a unit of its own). Its destructor is empty (leaf_0092dd90.cpp,
 * the key function). */
class Object016b0ec0 : public Counted00c14bc0, public Source00968d60 /* derived name */
{
  public:
    virtual ~Object016b0ec0();

    virtual int slot0();
    virtual int value();
    virtual int slot2();
    virtual int slot3();
    virtual int slot4();
};

/* derived names: the object the entries are built for: each keeps the
 * addresses of two of its parts; the count of the entries at +0x288
 * (FUN_00967fc0) */
struct Owner00967fc0 { /* derived name */
    u8 unknown0[0x70];
    u8 unknown70[0xb0];   /* +0x70: a part of its own (0x92ced7) */
    u8 unknown120[0x168]; /* +0x120: another (0x92cee0) */
    unsigned entryCount;  /* +0x288 */
};

/* derived names: where an entry stands, a member of its own: its first two
 * words, 1 and 0, are stored one by one (0x92d0f2, 0x92d0fe), as the parts
 * of a nested member are, where two fields of the entry itself are one
 * store of eight bytes */
struct State0092cec0 { /* derived name */

    State0092cec0(unsigned index, unsigned count)
        : idle(1), flags(0), index(index), count(count), instances(0), unknown14(0), unknown18(0)
    {
    }

    int idle;        /* +0x0: 1 until the source answers instances (0x92d8ba) */
    u32 flags;       /* +0x4 */
    unsigned index;  /* +0x8 */
    unsigned count;  /* +0xc */
    int instances;   /* +0x10 */
    int unknown14;   /* +0x14 */
    void *unknown18; /* +0x18: not traced */
};

/* derived names: what an entry keeps of the object it is built for and of its
 * source, a base without virtuals: its words are stored before the entry's
 * vptr (0x92cef2 to 0x92cf03, then 0x92cf0c), the entry's own after it
 * (0x92cf10), which only a base's are; the entry brings the first virtual,
 * so the base lies at +0x8 */
struct EntryBase0092cec0 { /* derived name */

    explicit EntryBase0092cec0(Owner00967fc0 *owner)
        : part8(owner->unknown70), part10(owner->unknown120), unknown18(0), unknown1c(0),
          unknown20(0), flags24(0), unknown28(0)
    {
    }

    void *part8;   /* +0x8: its owner's +0x70 */
    void *part10;  /* +0x10: its owner's +0x120 */
    int unknown18; /* +0x18: what the source answered */
    int unknown1c; /* +0x1c */
    int unknown20; /* +0x20 */
    int flags24;   /* +0x24 */
    int unknown28; /* +0x28 */
};

/* derived names: the class whose vtable is at 0x16b0ea0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_0092cec0
 * and its destructor FUN_0092d1a0). The element types of the
 * four plain arrays are not traced (no destructor: their blocks go back
 * through FUN_00ebf3f0, inlined by the link); each array has the lock word
 * at its +0x14 (0x92cfe4, 0x92d01f, 0x92d059, 0x92d09d, 0x92d0da). */
class Object016b0ea0 : public EntryBase0092cec0 /* derived name */
{
  public:
    Object016b0ea0(Owner00967fc0 *owner, unsigned index, unsigned count);
    virtual ~Object016b0ea0();

    /* derived name: an entry that has items is updated: its first item, its
     * int taken from its source when that one answers non-zero, the other
     * items, then its owner; the answers or'ed together. Inferred, in line in
     * its one caller, FUN_00968d60: the three functions beside that one
     * which go over the entries (FUN_009683f0, FUN_009686b0, FUN_009687e0)
     * each call a function of the entry's (0x9684ea, 0x968732, 0x96880a) */
    int update()
    {
        int changed = 0;
        if (items.size() != 0) {
            changed = items.at(0).get()->update();
            if (changed)
                unknown18 = source->value();
            for (unsigned j = 1, count = items.size(); j < count; ++j)
                changed |= items.at(j).get()->update();
            changed |= owner.get()->update();
        }
        return changed;
    }

    Owner00967fc0 *owner30;                         /* +0x30 */
    Ref00503fb0<Object016ccc70> pool;               /* +0x38 */
    Ref00503fb0<Owner00968d60> owner;               /* +0x40 */
    Array01343a80<Ref00503fb0<Item00968d60>> items; /* +0x48 */
    u8 unknown60[0x8];                              /* not set by the constructor */
    Array01343a80<void *> unknown68;                /* +0x68 */
    Array01343a80<void *> unknown80;                /* +0x80 */
    Source00968d60 *source;                         /* +0x98 */
    void *unknowna0;                                /* +0xa0 */
    Array01343a80<void *> unknowna8;                /* +0xa8 */
    Array01343a80<void *> unknownc0;                /* +0xc0 */
    void *unknownd8;                                /* +0xd8 */
    State0092cec0 state;                            /* +0xe0 */
};

static_assert(offsetof(Object016b0ea0, items) == 0x48 && offsetof(Object016b0ea0, source) == 0x98 &&
                  offsetof(Object016b0ea0, state) == 0xe0 && sizeof(Object016b0ea0) == 0x100,
              "Object016b0ea0");
static_assert(sizeof(Object016b0ec0) == 0x18 && sizeof(Object016ccc70) == 0x2058, "Object016b0ec0");

#endif
