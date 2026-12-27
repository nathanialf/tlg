/* src/include/tlg_game_task00d908d0.h: the work FUN_00d8d490 hands a job for
 * a large tree of nodes (FUN_00d680b0's job, its task at +0x30 of the job
 * with the vtable 0x16baef0). Every name here is derived. */
#ifndef TLG_GAME_TASK00D908D0_H
#define TLG_GAME_TASK00D908D0_H

#include "tlg_game_job00d680b0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the task FUN_00d8fe30 runs: the count its result is added
 * to and the node whose tree is walked (stored at 0xd8db96 and 0xd8db9a,
 * +0x40 and +0x48 of the job). Its destructors are 0xd908d0 (does nothing)
 * and the deleting one behind it. */
class Object00d908d0 : public JobTask00d680b0 /* derived name */
{
  public:
    Object00d908d0(int *total, Object016b85e0 *node) : total(total), node(node) {}

    virtual ~Object00d908d0();

    int *total;           /* +0x10 */
    Object016b85e0 *node; /* +0x18 */
};

#endif
