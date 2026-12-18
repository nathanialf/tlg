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
    virtual void slot0();                        /* derived name; not traced */
    virtual void slot1();                        /* derived name; not traced */
    virtual void slot2();                        /* derived name; not traced */
    virtual void slot3();                        /* derived name; not traced */
    virtual void slot4(Object00cef1f0 *object);  /* derived name */
    virtual void slot5();                        /* derived name; not traced */
    virtual void slot6();                        /* derived name; not traced */
    virtual void slot7(Object00cef210 *object);  /* derived name */
    virtual void slot8();                        /* derived name; not traced */
    virtual void slot9();                        /* derived name; not traced */
    virtual void slot10(Object00cef230 *object); /* derived name */
    virtual void slot11();                       /* derived name; not traced */
    virtual void slot12();                       /* derived name; not traced */
    virtual void slot13(Object00cef2a0 *object); /* derived name */
    virtual void slot14();                       /* derived name; not traced */
    virtual void slot15();                       /* derived name; not traced */
    virtual void slot16(Object00cef280 *object); /* derived name */
    virtual void slot17();                       /* derived name; not traced */
    virtual void slot18(void *argument);         /* derived name; not traced */
};

#endif
