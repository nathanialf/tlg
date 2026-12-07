/* src/include/tlg_game_object016a9ef0.h: the task of the jobs FUN_00482180
 * makes, the vtable at 0x16a9ef0 (config/vtables.derived.base.txt; game
 * region, docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A9EF0_H
#define TLG_GAME_OBJECT016A9EF0_H

#include "tlg_game_job00d680b0.h"

struct Item00482180; /* leaf_00482180.cpp */

/* derived names: an item (null for the last job) and the step's time,
 * which the jobs' function FUN_004a3870 reads at +0x10 and +0x18. A
 * destructor that does nothing (leaf_004a7a70.cpp): slot 0 the complete
 * destructor, slot 1 the deleting one (operator delete of the object). */
class Object016a9ef0 : public JobTask00d680b0 /* derived name */
{
  public:
    Object016a9ef0(Item00482180 *item_, float step_) : item(item_), step(step_) {}

    virtual ~Object016a9ef0();

    Item00482180 *item; /* +0x10 */
    float step;         /* +0x18 */
};

#endif
