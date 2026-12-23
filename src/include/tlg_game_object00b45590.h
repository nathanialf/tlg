/* src/include/tlg_game_object00b45590.h: the holder of the components
 * registered as "PostPhysicsPushExt" (FUN_00b76850, 0xb76c62), at +0x38 of
 * the physics' holder (tlg_game_object016b1bf0.h) (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00B45590_H
#define TLG_GAME_OBJECT00B45590_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b6c20.h"
#include "tlg_game_requests0139b6b0.h"

/* derived names: the class whose vtable is at 0x16b6110: the components at
 * +0x10 under the array's lock (+0x24; FUN_01333b70 calls slot 9 of each,
 * 0x133428e, FUN_00a108d0 slots 11 and 12) and the requests at +0x28 */
class Object00b45590 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object00b45590();

    RefArray0134f620<Object016b6c20> pushers;  /* +0x10 */
    Requests0139b6b0<Object016b6c20> requests; /* +0x28: its lock at +0x3c (0xa0f1c5) */
};

/* derived name: a component put into the list by its depth (leaf_00b45600.cpp) */
void FUN_00b45600(Object00b45590 *list, Object016b6c20 *pusher);

#endif
