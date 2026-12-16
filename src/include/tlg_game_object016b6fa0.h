/* src/include/tlg_game_object016b6fa0.h: the class of the vtable at
 * 0x16b6fa0 (game region, docs/TARGETS.md): no type info (its second word
 * 0), three slots: 0x1af750 (the folded empty function), FUN_00b85030
 * (leaf_00b85030.cpp) and 0x1af750 again. Its one instance is D_17ac740,
 * constant-initialised (its first word the vtable pointer 0x16b6fb0, no
 * constructor stores it), the pointer the registration FUN_00b83fb0 hands
 * the registry. The shape of Object016b79a8 (tlg_game_object016b79a8.h).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B6FA0_H
#define TLG_GAME_OBJECT016B6FA0_H

#include "tlg_game_object016b6fe8.h"

class Object016b6fa0 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; 0x1af750, not traced */
    virtual void FUN_00b85030(Object016b6fe8 *object);
    virtual void slot2(); /* derived name; 0x1af750, not traced */
};

extern Object016b6fa0 D_17ac740;

#endif
