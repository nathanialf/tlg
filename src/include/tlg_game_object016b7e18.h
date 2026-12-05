/* src/include/tlg_game_object016b7e18.h: the class whose vtable is at
 * 0x16b7e18 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B7E18_H
#define TLG_GAME_OBJECT016B7E18_H

#include "tlg_game_base016cbbf8.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"

/* derived names: the class whose vtable is at 0x16b7e18
 * (config/vtables.derived.base.txt), over Object01343880 (slots 5, 6 and 8
 * its, slot 7 overridden here), Base016d2068 (tlg_game_base016cbbf8.h) its
 * second base at +0x38 (cleared before the vptr is stored). 0x70 bytes; the
 * type registration names its fields from +0x48 ("CurveData", "target",
 * "property", "weight", "flags", "command", "time", "tag"). Its constructor
 * FUN_00bff9d0 (leaf_00bffb00.cpp) clears +0x48 to +0x58, stores 1.0 at +0x5c, 5 at
 * +0x60 and zero to +0x6c, then hands a reference to the object to
 * FUN_00bed900 (leaf_00bed900.cpp; the list at +0x80 of the holder at
 * +0xb8 of 0x5938c40). Slot 7 is the class's first virtual not defined in the
 * class, so this unit emits the vtable and with it the inline destructor:
 * its complete destructor 0x13a1bc0 a jump to the base-object one 0x13a1bf0
 * (D45), its deleting destructor 0x13a1bd0. */
class Object016b7e18 : public Object01343880, public Base016d2068 /* derived name */
{
  public:
    Object016b7e18(const Name &name);

    /* the base-object destructor FUN_013a1bf0: the body is empty; the names
     * at +0x6c and +0x58 and the references at +0x50 and +0x48 are released
     * in that order, then the base's members (Object016b9108's names at
     * +0x10 and +0xc) */
    virtual ~Object016b7e18() {}

    /* slot 7, FUN_00bffb00: named as the base's slot is (an override carries
     * the base's name) */
    virtual void FUN_001af750();

  private:
    Ref00503fb0<Object016b9108> curveData48; /* +0x48: registered "CurveData" */
    Ref00503fb0<Object016b9108> target50;    /* +0x50: registered "target" */
    Name property58;                         /* +0x58: registered "property" */
    float weight5c; /* +0x5c: registered "weight"; 1.0 from the constructor */
    int flags60;    /* +0x60: registered "flags"; 5 from the constructor, bit 0 tested by slot 7 */
    int command64;  /* +0x64: registered "command"; set to 1 by slot 7 */
    float time68;   /* +0x68: registered "time" */
    Name tag6c;     /* +0x6c: registered "tag" */
};

#endif
