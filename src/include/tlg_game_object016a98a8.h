/* src/include/tlg_game_object016a98a8.h: the class whose vtable is at 0x16a98a8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A98A8_H
#define TLG_GAME_OBJECT016A98A8_H

#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_names0134f760.h"
#include "tlg_game_object016c7810.h"
#include "tlg_types.h"

/* derived names: one of the two records of Object016a98a8, 0x110 bytes: a
 * set of five names (Names0134f760, its destructor out of line) and three
 * names further on, released by the implicit destructor from the last. */
struct Record00427cc0 {  /* derived name */
    Names0134f760 names; /* +0x0 */
    u8 unknown78[0x48];
    Name namec0; /* +0xc0 */
    u8 unknownc4[0x4];
    Name namec8; /* +0xc8 */
    u8 unknowncc[0x2c];
    Name namef8; /* +0xf8 */
    u8 unknownfc[0x14];
};

/* derived names: the class whose vtable is at 0x16a98a8
 * (config/vtables.derived.base.txt, stored by its creator FUN_004233f0 and
 * its destructor FUN_00427cc0), derived from Object016c78d0 (the destructor
 * ends with a jump to that class's, FUN_007b1d50). 0x270 bytes (`mov edi,
 * 0x270` before operator new in the creator). Two records of 0x110 bytes
 * from +0x50, torn down by the destructor from the last; the bytes at +0x40
 * are not traced. The destructor is the class's key function
 * (leaf_00427cc0.cpp), so that unit emits the vtable and the
 * destructors. */
class Object016a98a8 : public Object016c78d0 /* derived name */
{
  public:
    virtual ~Object016a98a8();

    virtual void slot9();  /* derived name; 0x427e80: not traced */
    virtual void slot10(); /* derived name; 0x427fb0: not traced */
    virtual void slot11(); /* derived name; 0x4282a0: not traced */
    /* slot 12 (0x429090): waits until no thread holds the lock */
    virtual void slot12(); /* derived name */

  private:
    u8 unknown40[0xc];
    Lock059458a4 lock4c;       /* +0x4c: taken and given back by slot 12 (derived name) */
    Record00427cc0 records[2]; /* +0x50 */
};

#endif
