/* src/include/tlg_game_objectarray.h: the class registered "ObjectArray"
 * (game region; docs/TARGETS.md) */
#ifndef TLG_GAME_OBJECTARRAY_H
#define TLG_GAME_OBJECTARRAY_H

#include "tlg_game_array.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"

/* "ObjectArray" (FUN_00e10cd0 registers it at 0xe15568 under
 * "ObjectArrayBase", 0x40 bytes) with one field, "objects" at +0x28. Ai2Ext
 * holds one at +0x308 (its registered "volumeReference"): the volumes its
 * states name, nodes */
class ObjectArray : public Object016b9108
{
  public:
    u8 unknown24[0x4];
    Array05943280<Object016b85e0 *> objects; /* +0x28: "objects" */
};

static_assert(__builtin_offsetof(ObjectArray, objects) == 0x28 && sizeof(ObjectArray) == 0x40,
              "ObjectArray's registered offset and size");

#endif
