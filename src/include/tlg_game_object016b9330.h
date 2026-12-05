/* src/include/tlg_game_object016b9330.h: the class whose vtable is at
 * 0x16b9330 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B9330_H
#define TLG_GAME_OBJECT016B9330_H

#include "tlg_game_base016cbbf8.h"
#include "tlg_game_object016b9108.h"

class Object016b9330;

/* derived names: what an Object016b9330 is linked with at +0x48: it points
 * back at +0x20. Nothing else of it is traced. */
struct Link00cd37e0 { /* derived name */
    u8 unknown0[0x20];
    Object016b9330 *owner20; /* +0x20 */
};

/* derived names: the class whose vtable is at 0x16b9330
 * (config/vtables.derived.base.txt, stored by FUN_00cd36c0), derived from
 * Object016b9108, linked both ways with the object at +0x48. Its complete
 * destructor (0xcd37e0; the deleting one 0xcd3890) breaks the link from both
 * ends when the other end still points to an object, then the base's
 * destructor is inlined (the two names). The destructor is the class's key
 * function, so leaf_00cd37e0.cpp emits the vtable. It is kept in the list
 * at +0x1b8 of the holder at +0xb0 of 0x5938c40 (FUN_00ce2780). */
class Object016b9330 : public Object016b9108, public Base016d2068 /* derived name */
{
  public:
    /* FUN_00cd36c0: the base built from the name, the links null, the range
     * and the kind, the link null, then the object put in its class's list
     * (func_00cd36c0.cpp); its four creators call it */
    Object016b9330(const Name &name, int kind);
    virtual ~Object016b9330();

  private:
    float unknown38; /* +0x38: -1e6 from the constructor */
    float unknown3c; /* +0x3c: 1e6 from the constructor */
    int kind;        /* +0x40: the constructor's argument */
    u8 unknown44[0x4];
    Link00cd37e0 *link48; /* +0x48 */
};

#endif
