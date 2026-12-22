/* src/include/tlg_game_holder00a8d620.h: the controller held at +0x310 of
 * Object016b2930 (tlg_game_object016b2930.h; game region; docs/TARGETS.md) */
#ifndef TLG_GAME_HOLDER00A8D620_H
#define TLG_GAME_HOLDER00A8D620_H

#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bdb18.h"

class Object016a9ba8;
class Object016b2930;

/* derived names: the object at +0x310, made by the constructor (FUN_00cbc5a0
 * with the type at 0x57cad78) and handed the object at once (its slot 8);
 * its slots 6 and 9 are given the object by slot 11 of the class at
 * 0x16a9ba8 (FUN_00471a40), the others are not traced */
class Controller00471a40 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5();                       /* derived name; not traced */
    virtual void slot6(Object016a9ba8 *object); /* derived name; not traced */
    virtual void slot7();                       /* derived name; not traced */
    virtual void slot8(Object016b2930 *object); /* derived name; not traced */
    virtual void slot9(Object016a9ba8 *object); /* derived name; not traced */

    /* the receiver of the controller's messages, null when none is held
     * (holder00a8d620_target.cpp) */
    Object016bdb18 *target() const; /* derived name */

    u8 unknown24[0x4];
    /* +0x28: the receiver: slot 11 reads its links' count (+0x30) and its
     * +0x40 (FUN_00471a40), slots 7 and 8 of Object016b2930 empty its ring
     * (FUN_01367fa0) */
    Ref00503fb0<Object016bdb18> target28;
    u8 unknown30[0x3c];
    int unknown6c; /* +0x6c: set to 1 when the receiver has no link or is not active */
};

#endif
