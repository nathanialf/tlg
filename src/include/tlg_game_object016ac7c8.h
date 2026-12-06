/* src/include/tlg_game_object016ac7c8.h: the class whose vtable is at 0x16ac7c8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AC7C8_H
#define TLG_GAME_OBJECT016AC7C8_H

#include "tlg_game_array.h"
#include "tlg_game_object00ced570.h"
#include "tlg_types.h"

/* derived names: the class whose vtable is at 0x16ac7c8
 * (config/vtables.derived.base.txt, stored by FUN_00704230 FUN_00712f40),
 * over Object00ced570 (slot 7, 0x719ab0, runs that class's slot 7,
 * 0xcebe40, first, then names the object at +0xbf8 after itself and its
 * node, leaf_00719ab0.cpp), 0xade0 bytes (`mov edi, 0xade0` before operator
 * new in its creator FUN_006e1da0). Its constructor 0x704230 stores this
 * vtable at +0x0 (0x70434a); the 0x16b4ac0 it also stores (0x70f9af) is
 * another object's, one it allocates. Its constructor and its destructor
 * (slot 0, 23,170 bytes) are not written; of its fields only the ones slots
 * 7 and 10 read are traced. */
class Object016ac7c8 : public Object00ced570 /* derived name */
{
  public:
    Object016ac7c8(const Name &name); /* 0x704230, its row named after it (D15) */
    virtual ~Object016ac7c8();

    /* slot 7 (FUN_00719ab0): named as the base's slot is */
    virtual void FUN_001af750();

    unsigned FUN_00724a90(Array05943280<Object016b9108 *> &objects) const;

    /* the object at +0xb38, by value (slot 10 reads it before the array
     * grows) */
    Object016b9108 *object() const /* derived name */
    {
        return unknownb38;
    }

  private:
    u8 unknown60[0xad8];
    Object016b9108 *unknownb38; /* +0xb38: what slot 10 hands out; not traced */
    u8 unknownb40[0xb8];
    Object016b9108 *namedbf8; /* +0xbf8: the object slot 7 names (derived name) */
    void *unknownc00;         /* +0xc00: tested by slot 7; not traced */
    u8 unknownc08[0xa1d8];    /* to 0xade0 */
};

#endif
