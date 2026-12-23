/* src/include/tlg_game_task016b7c58.h: the task of the jobs FUN_013a3900
 * makes (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TASK016B7C58_H
#define TLG_GAME_TASK016B7C58_H

#include "tlg_game_job00d680b0.h"
#include "tlg_game_object013a3900.h"

/* derived names: the task of FUN_00bedaa0, named for its vtable (0x16b7c58, stored at
 * 0x13a49ed) */
class Object016b7c58 : public JobTask00d680b0 /* derived name */
{
  public:
    Object016b7c58(Object013a3900 *object, float time) : object(object), time(time) {}

    Object013a3900 *object; /* +0x10 */
    float time;             /* +0x18: the game's +0x19c */
};

void FUN_00bedaa0(Object016b7c58 *task); /* derived name; leaf_00bedaa0.cpp */

#endif
