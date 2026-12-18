/* src/include/tlg_game_target00cf8210.h: the object at +0x370 of the queue
 * (tlg_game_object01388080.h), moved from leaf_00cf8210.cpp (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TARGET00CF8210_H
#define TLG_GAME_TARGET00CF8210_H

#include "tlg_types.h"
#include "tlg_game_object016be8d0.h"
#include "tlg_game_object00cef210.h"
#include "tlg_game_object00eb2af0.h"
#include "tlg_game_object00cef2a0.h"
#include "tlg_game_object00cef280.h"

/* derived names: the object at +0x370 of the queue: it makes the factory's
 * objects (slot 12 given a description at 0xcdd174, the object returned)
 * and is handed each one back when the queue takes it out of its list
 * (leaf_013b0460.cpp: slots 4, 7, 10, 13 and 16, one to each class, the
 * object left in rsi); slot 18 is called by FUN_00cf8210. Its vtable is
 * not traced. */
class Target00cf8210 /* derived name */
{
  public:
    virtual void slot0();                       /* derived name; not traced */
    virtual void slot1();                       /* derived name; not traced */
    virtual void slot2();                       /* derived name; not traced */
    virtual void slot3();                       /* derived name; not traced */
    virtual void slot4(Object00cef1f0 *object); /* derived name */
    virtual void slot5();                       /* derived name; not traced */
    virtual void slot6();                       /* derived name; not traced */
    virtual void slot7(Object00cef210 *object); /* derived name */
    virtual void slot8();                       /* derived name; not traced */
    /* the object made for a motor (slot 9 of the vtable at 0x16be610,
     * FUN_00ea8480: null when it is not kept) */
    virtual Object00cef280 *slot9(Target00ea8480 *motor); /* derived name */
    /* a motor's object handed back by its remover (FUN_013b05f0: the
     * creator's motors hand their +0x48 object to it, 0xcdef07 to 0xcdef3e) */
    virtual void slot10(Object00cef280 *object); /* derived name */
    /* a motor's object dropped (FUN_00ea8500: its slot 2, then 1) */
    virtual int slot11(Object00cef280 *object);  /* derived name */
    virtual void slot12();                       /* derived name; not traced */
    virtual void slot13(Object00cef2a0 *object); /* derived name */
    virtual void slot14();                       /* derived name; not traced */
    /* the body made for a component (slot 15 of the vtable at 0x16be610,
     * FUN_00ea8520: one class to each physicsType, the component and the
     * record kept in it, 0xea85a2 and 0xea85a6; null when none is made) */
    virtual Object00cef230 *slot15(PhysicsExt *ext, Record00eb2af0 *record); /* derived name */
    /* a body handed back by its remover (FUN_013b0460: the bodies slot 15 of
     * the vtable at 0x16be610 makes, FUN_00ea8520, reach it from
     * FUN_00ce4d10 at 0xce506f and FUN_00ce50e0 at 0xce5185) */
    virtual void slot16(Object00cef230 *object); /* derived name */
    virtual void slot17();                       /* derived name; not traced */
    virtual void slot18(void *argument);         /* derived name; not traced */
};

#endif
