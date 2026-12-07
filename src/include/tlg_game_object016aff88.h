/* src/include/tlg_game_object016aff88.h: the class whose vtable is at 0x16aff88
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AFF88_H
#define TLG_GAME_OBJECT016AFF88_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16aff88
 * (config/vtables.derived.base.txt, stored by FUN_008b5220 FUN_008b54e0), 0x1a0 bytes
 * (`mov edi, 0x1a0` before operator new in its creator FUN_008b2700),
 * derived from Object016b9108 (its constructor 0x8b5220 first calls 0xcb6310, that
 * class's constructor). Its constructor is not written; its fields are
 * traced where the destructor tears them down (FUN_008b54e0: FUN_008b6370
 * called with the object and the int at +0x48 cleared, then the members,
 * last first, then the root's body in line). The destructor is the class's
 * key function (leaf_008b54e0.cpp), so that unit emits the vtable and the
 * destructors. */
class Object016aff88 : public Object016b9108 /* derived name */
{
  public:
    Object016aff88(const Name &name); /* 0x8b5220, its row named after it (D15) */
    virtual ~Object016aff88();

    /* the object held at +0x70, as a reference of its own (FUN_008bfc30
     * raises it, reads the name at +0x2c and drops it) */
    Ref00503fb0<Object016b9108> held() const /* derived name */
    {
        return held70;
    }

  private:
    /* slot 8, called first by the destructor with the object (0x8b54f8;
     * leaf_008b6370.cpp): the objects at +0xa8 handed to FUN_00c57220 and
     * the array emptied, FUN_008b6090, the references at +0xa0 and +0x70
     * emptied, the state reset */
    void FUN_008b6370(); /* derived name */

    u8 unknown24[0x24];
    int unknown48; /* +0x48: zero from the constructor, cleared by the destructor */
    int unknown4c; /* +0x4c: 0 from FUN_008b6370 */
    int unknown50; /* +0x50: -1 from FUN_008b6370 */
    u8 unknown54[0x10];
    int unknown64; /* +0x64: cleared by FUN_008b6370 while the game's +0x80 is set */
    u8 unknown68[0x8];
    Ref00503fb0<Object016b9108> held70; /* +0x70 */
    Name name78;                        /* +0x78 */
    Name name7c;                        /* +0x7c */
    Name name80;                        /* +0x80 */
    Name name84;                        /* +0x84 */
    u8 unknown88[0x8];
    Name name90;                        /* +0x90 */
    Name name94;                        /* +0x94 */
    Ref00503fb0<Object016b9108> held98; /* +0x98 */
    Ref00503fb0<Object016b9108> helda0; /* +0xa0 */
    Object0134f620 objectsa8;           /* +0xa8 */
    Array01343a80<Name> namesc0;        /* +0xc0 */
    Array01343a80<Name> namesd8;        /* +0xd8 */
    Array01343a80<Name> namesf0;        /* +0xf0 */
    Array01343a80<Name> names108;       /* +0x108 */
    Array01343a80<Name> names120;       /* +0x120 */
    Array01343a80<Name> names138;       /* +0x138 */
    Array01343a80<Name> names150;       /* +0x150 */
    Object0134f620 objects168;          /* +0x168 */
    Array01343a80<Name> names180;       /* +0x180 */
    int unknown198;                     /* +0x198: 0 from FUN_008b6370 */
    u8 unknown19c[0x4];
};

#endif
