/* src/include/tlg_game_object016b0888.h: the job FUN_008f2900 (slot 14 of
 * Object016b06b0) makes: its task, the vtable at 0x16b0888, and the object
 * the task reads (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016B0888_H
#define TLG_GAME_OBJECT016B0888_H

#include "tlg_game_job00d680b0.h"
#include "tlg_game_object016b54b8.h"
#include "tlg_types.h"

/* derived names: the task of the job (the vtable at 0x16b0888, stored at
 * 0x8f29ad; a destructor that does nothing: slot 0 the complete one, slot 1
 * the deleting one): the object, and the float its largest value goes to */
class Object016b0888 : public JobTask00d680b0 /* derived name */
{
  public:
    Object016b0888(Object016b54b8 *object_, float *result_) : object(object_), result(result_) {}

    virtual ~Object016b0888();

    Object016b54b8 *object; /* +0x10 */
    float *result;          /* +0x18 */
};

/* the job's function (leaf_008f3ab0.cpp) */
void FUN_008f3ab0(JobTask00d680b0 *task); /* derived name */

#endif
