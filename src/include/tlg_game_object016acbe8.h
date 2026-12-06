/* src/include/tlg_game_object016acbe8.h: the class whose vtable is at 0x16acbe8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016ACBE8_H
#define TLG_GAME_OBJECT016ACBE8_H

#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object0134f620.h"

/* derived names: the class whose vtable is at 0x16acbe8
 * (config/vtables.derived.base.txt, stored by FUN_00767b40 FUN_00768000), 0x280 bytes
 * (`mov edi, 0x280` before operator new in its creator FUN_007679e0),
 * derived from Object00774560 (its constructor 0x767b40 first calls 0x774370, that
 * class's constructor). Its constructor is not written, and its fields are
 * not traced. */
class Object016acbe8 : public Object00774560 /* derived name */
{
  public:
    Object016acbe8(const Name &name); /* 0x767b40, its row named after it (D15) */
    virtual ~Object016acbe8();
    void slot15(); /* FUN_0076cd70 */

  private:
    /* derived name: the class of the references at +0x1b0, one no other
     * array holds: their array's destructor is in line in the class's
     * (cookbook 6801) */
    struct Element00768000 : Object016b9108 {};

    Name namefc;  /* +0xfc */
    Name name100; /* +0x100 */
    u8 unknown104[0x4];
    Ref00503fb0<Object016b9108> held108; /* +0x108 */
    Ref00503fb0<Object016b9108> held110; /* +0x110 */
    Ref00503fb0<Object016b9108> held118; /* +0x118 */
    u8 unknown120[0x60];
    Ref00503fb0<Object016b9108> held180; /* +0x180 */
    u8 unknown188[0x28];
    Array05943280<Ref00503fb0<Element00768000>> objects1b0; /* +0x1b0 */
    Object0134f620 objects1c8;                              /* +0x1c8 */
    u8 unknown1e0[0x30];
    /* +0x210: a counted reference to an object that holds links
     * (tlg_game_links00c63970.h), emptied by slot 15 */
    AtomicRef0045c470<Object016bdb18> held210;
    u8 unknown218[0x50];
    Array05943280<u32> unknown268; /* +0x268: element type not traced */
};

#endif
