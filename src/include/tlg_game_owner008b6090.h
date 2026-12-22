/* src/include/tlg_game_owner008b6090.h: an object that holds another by
 * its name, the groups of the held object and their entries (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OWNER008B6090_H
#define TLG_GAME_OWNER008B6090_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_types.h"

/* derived names: the referenced class of FUN_008c1c70's array
 * (leaf_008c1c70.cpp) */
class Value008c1c70 : public Object016b9108 /* derived name */
{
};

/* derived names: an entry of a group (FUN_008b6090): the object it holds at
 * +0x28 and, once the object is let go, the object's name at +0x30 */
struct Entry008b6090 { /* derived name */
    u8 unknown0[0x28];
    AtomicRef0045c470<Object016b9108> object28; /* +0x28 */
    Name name30;                                /* +0x30: the held object's name */
};

/* derived names: a group: references to its values at +0x30, their names
 * at +0x48 and its entries at +0x78 */
struct Group008b6090 { /* derived name */
    u8 unknown0[0x30];
    /* +0x30: emptied by the typed layer's clear() (FUN_008c1c70, 0x8b6293) */
    RefArray0134f620<Value008c1c70> values30;
    Array05943280<Name> names48; /* +0x48 */
    u8 unknown60[0x18];
    Array05943280<Entry008b6090 *> entries78; /* +0x78 */
};

/* derived names: the object FUN_008b6090 lets go of, its groups at +0x40
 * and, at +0x30, the count of references it holds besides its owner's */
class Object008b6090 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0xc];
    int references30; /* +0x30 */
    u8 unknown34[0xc];
    Array05943280<Group008b6090 *> groups40; /* +0x40 */
};

/* derived names: the object FUN_008b6090 is called on (by FUN_008b6370,
 * FUN_008b6580 and FUN_008b7080), the argument of FUN_008b6540 (a function
 * of the vtable at 0x16aff88, which calls its slot 7): a name at +0x94 and
 * the object it names held at +0x98 (looked up by FUN_008b6580, its type
 * the one the pointer at 0x581f038 holds, else made). One class over the
 * two views of rounds 755E and before (leaf_008b6090.cpp,
 * leaf_008b6540.cpp), merged in round 811D. */
class Owner008b6090 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual void slot7(); /* derived name; not traced */

    u8 unknown8[0x44];
    unsigned unknown4c; /* +0x4c: zero for an owner with nothing to let go */
    int unknown50;      /* +0x50: -1 once let go */
    u8 unknown54[0x1c];
    AtomicRef0045c470<Object016b9108> held70; /* +0x70 */
    Name name78;                              /* +0x78 */
    Name name7c;                              /* +0x7c */
    u8 unknown80[0x14];
    Name name94;                                /* +0x94: the object's name */
    AtomicRef0045c470<Object008b6090> object98; /* +0x98 */
    u8 unknownA0[0x8];
    Array05943280<Ref00503fb0<Object016b9108>> refsA8; /* +0xa8 */
    Array05943280<Name> namesC0;                       /* +0xc0 */
    u8 unknownD8[0xc0];
    int unknown198; /* +0x198 */
};

/* derived name: the type of the object an owner holds at +0x98 */
extern Type00503fb0 *D_581f038;

void FUN_008b6090(Owner008b6090 *owner); /* derived name */
int FUN_008b6580(Owner008b6090 *owner);  /* derived name */
void FUN_008b6970(Owner008b6090 *owner); /* derived name */

#endif
