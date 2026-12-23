/* src/include/tlg_game_task016d1d58.h: the task of the jobs FUN_00ce1d20
 * makes, one for each entry of the queue at +0xb0 of the object at 0x5938c40
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TASK016D1D58_H
#define TLG_GAME_TASK016D1D58_H

#include "tlg_game_job00d680b0.h"
#include "tlg_game_object01388080.h"

/* derived names: the task of FUN_013b0c40, named for its vtable (0x16d1d58, stored at
 * 0xce1e7f; its slots the folded empty destructors 0x1af750 and 0x21a00) */
class Object016d1d58 : public JobTask00d680b0 /* derived name */
{
  public:
    Object016d1d58(Entry05938c40 *entry, float time) : entry(entry), time(time) {}

    Entry05938c40 *entry; /* +0x10 */
    float time;           /* +0x18: the queue's +0x39c */
};

void FUN_013b0c40(Object016d1d58 *task); /* derived name; leaf_013b0c40.cpp */

#endif
