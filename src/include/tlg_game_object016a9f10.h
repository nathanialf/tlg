/* src/include/tlg_game_object016a9f10.h: the task of the jobs FUN_004829d0
 * makes, the vtable at 0x16a9f10 (config/vtables.derived.base.txt; game
 * region, docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A9F10_H
#define TLG_GAME_OBJECT016A9F10_H

#include "tlg_game_job00d680b0.h"

class SimpleSoldierAi2Ext; /* tlg_game_simplesoldierai2ext.h */

/* derived names: a soldier (null for the first job) and the time, stored at
 * +0x10 and +0x18 (0x482af6, 0x482aff). A destructor that does nothing
 * (leaf_004a7a50.cpp): slot 0 the complete destructor, slot 1 the deleting
 * one (operator delete of the object). */
class Object016a9f10 : public JobTask00d680b0 /* derived name */
{
  public:
    Object016a9f10(SimpleSoldierAi2Ext *soldier_, float time_) : soldier(soldier_), time(time_) {}

    virtual ~Object016a9f10();

    SimpleSoldierAi2Ext *soldier; /* +0x10 */
    float time;                   /* +0x18 */
};

#endif
