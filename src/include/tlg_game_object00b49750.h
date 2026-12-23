/* src/include/tlg_game_object00b49750.h: the holder of the components of
 * Object016b7058's class, at +0x50 of the physics' holder (tlg_game_object016b1bf0.h) (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00B49750_H
#define TLG_GAME_OBJECT00B49750_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b7058.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_requests0139b6b0.h"

/* derived names: the class whose vtable is at 0x16b6288: the components at
 * +0x10 under the array's lock (+0x24, 0xa0948e), each handed to
 * FUN_00b868e0, and the requests to add or remove one at +0x28 under theirs
 * (+0x3c, 0xa09575) */
class Object00b49750 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object00b49750();

    RefArray0134f620<Object016b7058> components; /* +0x10 */
    Requests0139b6b0<Object016b7058> requests;   /* +0x28 */
};

#endif
