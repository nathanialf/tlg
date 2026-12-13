/* src/include/tlg_game_object016ae5f8.h: the class whose vtable is at 0x16ae5f8
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AE5F8_H
#define TLG_GAME_OBJECT016AE5F8_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived names: the 0xe0-byte records of Object016ae5f8 from +0x70
 * (twenty: its destructor walks them last first, `add rbx, -0xe0`): four
 * arrays of elements with no destructor, whose blocks it gives back; the
 * element types and the other fields are not traced */
struct Record016ae5f8 {           /* derived name */
    Array05943280<u32> unknown0;  /* +0x0 */
    Array05943280<u32> unknown18; /* +0x18 */
    Array05943280<u32> unknown30; /* +0x30 */
    u8 unknown48[0x68];
    Array05943280<u32> unknownb0; /* +0xb0 */
    u8 unknownc8[0x18];
};

/* derived name: the class of the three objects FUN_00812ec0 is given, one
 * over the references' (`cmp rsi, rbx` at 0x812ef4, the new pointer
 * first); not traced */
struct Object00812ec0 : Object016b9108 {};

/* derived names: the class whose vtable is at 0x16ae5f8
 * (config/vtables.derived.base.txt, stored by FUN_008125d0 FUN_00812ac0), 0x1240 bytes
 * (`mov edi, 0x1240` before operator new in its creator FUN_00812470),
 * derived from Object016b9108 (its constructor 0x8125d0 first calls 0xcb6310, that
 * class's constructor). Its constructor is not written; its fields are
 * traced where its destructor (FUN_00812ac0, the key function; FUN_00812ea0
 * the deleting one) tears them down. */
class Object016ae5f8 : public Object016b9108 /* derived name */
{
  public:
    Object016ae5f8(const Name &name); /* 0x8125d0, its row named after it (D15) */
    virtual ~Object016ae5f8();

    /* FUN_00812ec0, called by FUN_008178a0 */
    void setObjects(Object00812ec0 *first, Object00812ec0 *second,
                    Object00812ec0 *third); /* derived name */

  private:
    u8 unknown24[0x3c];
    float angle60; /* +0x60 */
    float angle64; /* +0x64 */
    u8 unknown68[0x8];
    Record016ae5f8 records[20];                 /* +0x70 */
    AtomicRef0045c470<Object016b9108> held11f0; /* +0x11f0 */
    AtomicRef0045c470<Object016b9108> held11f8; /* +0x11f8 */
    AtomicRef0045c470<Object016b9108> held1200; /* +0x1200 */
    /* +0x1208: each object handed to FUN_00c57220 by the destructor's
     * body */
    Object0134f620 objects1208;
    Array05943280<u32> unknown1220; /* +0x1220: element type not traced */
    /* the rest of the 0x1240 bytes (registered "ElectricityEffect", size
     * 0x1240, at 0x1c326c) */
    u8 unknown1238[0x8];
};

#endif
