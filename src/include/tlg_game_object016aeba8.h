/* src/include/tlg_game_object016aeba8.h: the class whose vtable is at 0x16aeba8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AEBA8_H
#define TLG_GAME_OBJECT016AEBA8_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16aeba8
 * (config/vtables.derived.base.txt, stored by FUN_0082d3d0 FUN_0082d620), 0x148 bytes
 * (`mov edi, 0x148` before operator new in its creator FUN_0082aa80),
 * derived from Object016b9108 (its constructor 0x82d3d0 first calls 0xcb6310, that
 * class's constructor). Its constructor is not written, and its fields are
 * not traced. */
class Object016aeba8 : public Object016b9108 /* derived name */
{
  public:
    Object016aeba8(const Name &name); /* 0x82d3d0, its row named after it (D15) */
    virtual ~Object016aeba8();

    /* derived names: the classes of the references at +0x38 and +0xe0,
     * each one no other array holds: their arrays' destructors are in
     * line in the class's (cookbook 6801) */
    struct Element0082d620a : Object016b9108 {};

    struct Element0082d620b : Object016b9108 {};

  private:
    u8 unknown24[0x8];
    Name name2c;                                            /* +0x2c */
    Name name30;                                            /* +0x30 */
    Name name34;                                            /* +0x34 */
    Array05943280<Ref00503fb0<Element0082d620a>> objects38; /* +0x38 */
    Array05943280<Name> names50;                            /* +0x50 */
    Array05943280<Name> names68;                            /* +0x68 */
    Array05943280<Name> names80;                            /* +0x80 */
    Array05943280<Name> names98;                            /* +0x98 */
    Array05943280<Name> namesb0;                            /* +0xb0 */
    Object0134f620 objectsc8;                               /* +0xc8 */
    Array05943280<Ref00503fb0<Element0082d620b>> objectse0; /* +0xe0 */
    u8 unknownf8[0x20];
    Ref00503fb0<Object016b9108> held118; /* +0x118 */
    Ref00503fb0<Object016b9108> held120; /* +0x120 */
    Array05943280<u32> unknown128;       /* +0x128: element type not traced */
    u8 unknown140[0x8];
};

#endif
