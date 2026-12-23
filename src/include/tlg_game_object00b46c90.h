/* src/include/tlg_game_object00b46c90.h: the holder of the components of
 * Object016b6dc8's class, at +0x48 of the physics' holder (tlg_game_object016b1bf0.h) (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00B46C90_H
#define TLG_GAME_OBJECT00B46C90_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b6dc8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_requests0139b6b0.h"

/* derived names: the class whose vtable is at 0x16b6188: the components at
 * +0x10 by the value at +0x38 of each (FUN_00a092d0, 0xa0fef7), under the
 * array's lock (+0x24, 0xa0f8b8), and the requests to add or remove one at
 * +0x28 under theirs (+0x3c, 0xa0fd1d; queued by FUN_00b46d00 and
 * FUN_00b46ed0) */
class Object00b46c90 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object00b46c90();

    RefArray0134f620<Object016b6dc8> components; /* +0x10 */
    Requests0139b6b0<Object016b6dc8> requests;   /* +0x28 */
};

/* derived names: a request to add a constraint and one to remove it
 * (leaf_00b470a0.cpp) */
void FUN_00b46d00(Object00b46c90 *list, Object016b6dc8 *constraint);
void FUN_00b46ed0(Object00b46c90 *list, Object016b6dc8 *constraint);

/* derived name: a constraint put into the list by its depth
 * (leaf_00b47170.cpp) */
void addConstraint(Object00b46c90 *list, Object016b6dc8 *constraint);

#endif
