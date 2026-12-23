/* src/include/tlg_game_task00228980.h: the tasks of the jobs FUN_00227900
 * makes (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TASK00228980_H
#define TLG_GAME_TASK00228980_H

#include "tlg_game_job00d680b0.h"
#include "tlg_game_record00228980.h"

/* derived names: the task of FUN_00228980, the whole record's update (vtable
 * 0x16a7910: its destructors 0x228d30 and 0x228d40) */
class Object016a7910 : public JobTask00d680b0 /* derived name */
{
  public:
    Object016a7910(Record00228980 *record, float time) : record(record), time(time) {}

    virtual ~Object016a7910();

    Record00228980 *record; /* +0x10 */
    float time;             /* +0x18 */
};

/* derived names: the task of FUN_00228a60, one component's update (vtable
 * 0x16a7930: its destructors 0x228d10 and 0x228d20) */
class Object016a7930 : public JobTask00d680b0 /* derived name */
{
  public:
    Object016a7930(SimpleAi2Ext *component, float time) : component(component), time(time) {}

    virtual ~Object016a7930();

    SimpleAi2Ext *component; /* +0x10 */
    float time;              /* +0x18 */
};

void FUN_00228980(Object016a7910 *task); /* derived name; leaf_00228980.cpp */
void FUN_00228a60(Object016a7930 *task); /* derived name; leaf_00228a60.cpp */

#endif
