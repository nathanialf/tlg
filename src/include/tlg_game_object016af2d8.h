/* src/include/tlg_game_object016af2d8.h: the class whose vtable is at 0x16af2d8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AF2D8_H
#define TLG_GAME_OBJECT016AF2D8_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object01372e50.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_record01372af0.h"

/* derived names: the groups at +0xa0 and +0xc0 of the class below, 0x20 bytes
 * each: a pointer cleared and the entries emptied by the constructor
 * (`mov qword [r12+0xa0], 0` then FUN_01372960 on +0xa8, the same for
 * +0xc0 and +0xc8); the destructor empties the second group's entries,
 * then the first's, each in line (0x8808f2, 0x880a4f) */
struct Group00880310 /* derived name */
{
    void *unknown0;                       /* +0x0 */
    Array01343a80<Entry01372960> entries; /* +0x8 */
};

/* derived names: the class whose vtable is at 0x16af2d8
 * (config/vtables.derived.base.txt, stored by FUN_0087fe50 FUN_00880310), 0x250 bytes
 * (`mov edi, 0x250` before operator new in its creator FUN_00879880),
 * derived from Object016c81c0 (its constructor 0x87fe50 first calls 0xd68470, that
 * class's constructor). Its constructor is not written; its fields are
 * traced where the destructor tears them down (FUN_00880310: the members,
 * last first, then the base's complete destructor, the tail jump to
 * 0xd687e0). The destructor is the class's key function
 * (leaf_00880310.cpp), so that unit emits the vtable and the destructors. */
class Object016af2d8 : public Object016c81c0 /* derived name */
{
  public:
    Object016af2d8(const Name &name); /* 0x87fe50, its row named after it (D15) */
    virtual ~Object016af2d8();

  private:
    u8 unknown98[0x8];
    Group00880310 groupa0;    /* +0xa0 */
    Group00880310 groupc0;    /* +0xc0 */
    Record01372af0 recorde0;  /* +0xe0: reset by FUN_01372af0 in the constructor */
    Record01372c50 record110; /* +0x110: reset by FUN_01372c50 in the constructor */
    void *unknown178[2];      /* +0x178 */
    /* +0x188: 48-byte elements with a virtual destructor, emptied in line by
     * the constructor (0x880091) */
    Array01343a80<Element01372af0> elements188;
    Ref00503fb0<Object016b9108> held1a0; /* +0x1a0 */
    Object0134f620 objects1a8;           /* +0x1a8 */
    Ref00503fb0<Object016b9108> held1c0; /* +0x1c0 */
    Name name1c8;                        /* +0x1c8 */
    Ref00503fb0<Object016b9108> held1d0; /* +0x1d0 */
    Name name1d8;                        /* +0x1d8 */
    u8 unknown1dc[0xc];
    Ref00503fb0<Object016b9108> held1e8; /* +0x1e8 */
    Array01343a80<Name> names1f0;        /* +0x1f0 */
    u8 unknown208[0x30];
    Ref00503fb0<Object016b9108> held238; /* +0x238 */
    u8 unknown240[0x10];
};

#endif
