/* src/include/tlg_game_object016b1ac8.h: the holder of the timed force
 * fields, at +0x30 of the physics' holder (tlg_game_object016b1bf0.h) (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1AC8_H
#define TLG_GAME_OBJECT016B1AC8_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_element00a02680.h"
#include "tlg_game_object016b1af0.h"
#include "tlg_game_requests0139b6b0.h"

/* derived names: the class of the vtable at 0x16b1ac8
 * (config/vtables.derived.base.txt; made by FUN_001bd010): the record
 * 0x134f620 tears down at +0x10, an owned block at +0x28, the record
 * 0x139b6b0 tears down at +0x40 and an owned block at +0x58. Its complete
 * destructor 0xa01c20 releases them from the last to the first, the first as
 * a tail call, and calls no base; the deleting one 0xa01cd0 is the
 * compiler's. The other members are not traced. */
class Object016b1ac8 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object016b1ac8();

    /* +0x10: the components a field acts on (0xa0d619), registered as
     * "ForceFieldProbe" (0xa0321d) */
    RefArray0134f620<Object016b1af0> components;
    Array01343a80<Element00a02680> fields;     /* +0x28: the fields at work (0xa0ce38 on) */
    Requests0139b6b0<Object016b1af0> requests; /* +0x40: components to add or remove */
    Array01343a80<Element00a02680> pending;    /* +0x58: the fields to add, by FUN_00a02680 */
};

#endif
