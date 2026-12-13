/* src/include/tlg_game_object016b8c98.h: the class whose vtable is at
 * 0x16b8c98 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B8C98_H
#define TLG_GAME_OBJECT016B8C98_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ba468.h"

/* derived name: an element of the array at +0x288 of the class below,
 * 0x20 bytes (`shl rax, 5` over the index), an owned block at +0x8 the only
 * part with a destructor. The rest is not traced. */
struct Element00ca2bc0 { /* derived name */
    u8 unknown0[0x8];
    OwnedBlock05943280 block; /* +0x8 */
    u8 unknown10[0x10];
};

/* derived names: the class whose vtable is at 0x16b8c98
 * (config/vtables.derived.base.txt, stored by its creator FUN_00ca2960,
 * leaf_00ca2960.cpp), registered as "Model" (type record 0x59453d8, 0x2c0
 * bytes, parent "SceneRoot": regs.txt), derived from Object016ba468
 * (tlg_game_object016ba468.h). Its complete destructor FUN_00ca2bc0 (the
 * class's key function, leaf_00ca2bc0.cpp, so that file emits the vtable) is
 * the members': the counted references at +0x2a8 and +0x2a0, the array at
 * +0x288 (each element's block, then the array's own) and the counted
 * reference at +0x280, then the base's destructor as a tail call.
 * FUN_00ca2e20, slot 1, is the deleting one, which calls it. */
class Object016b8c98 : public Object016ba468 /* derived name */
{
  public:
    /* inlined in the creator: the base's constructor in line, the vptr,
     * then the members in their order (0xca2b02 to 0xca2b7c) */
    Object016b8c98(const Name &name)
        : Object016ba468(name), unknown2b0(false), unknown2b1(false), unknown2b2(true)
    {
    }

    virtual ~Object016b8c98();

  private:
    Ref00503fb0<Object016b9108> held280;     /* +0x280 */
    Array01343a80<Element00ca2bc0> array288; /* +0x288 */
    Ref00503fb0<Object016b9108> held2a0;     /* +0x2a0 */
    Ref00503fb0<Object016b9108> held2a8;     /* +0x2a8 */
    bool unknown2b0;                         /* +0x2b0: false from the creator */
    bool unknown2b1;                         /* +0x2b1: false from the creator */
    bool unknown2b2;                         /* +0x2b2: true from the creator */
    u8 unknown2b3[0xd];                      /* the rest of the 0x2c0 bytes; not traced */
};

#endif
