/* src/include/tlg_game_object016a9ed0.h: the task of the job FUN_004820a0
 * makes, the vtable at 0x16a9ed0 (config/vtables.derived.base.txt; game
 * region, docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A9ED0_H
#define TLG_GAME_OBJECT016A9ED0_H

#include "tlg_game_job00d680b0.h"

struct Object004820a0; /* derived name: the object FUN_004820a0 is given; not traced */

/* derived names: the object and a float, which the job's function
 * FUN_004a2de0 reads at +0x10 and +0x18. A destructor that does nothing
 * (leaf_004a7a90.cpp): slot 0 the complete destructor, slot 1 the deleting
 * one (operator delete of the object). */
class Object016a9ed0 : public JobTask00d680b0 /* derived name */
{
  public:
    Object016a9ed0(Object004820a0 *object_, float value_) : object(object_), value(value_) {}

    virtual ~Object016a9ed0();

    Object004820a0 *object; /* +0x10 */
    float value;            /* +0x18 */
};

#endif
