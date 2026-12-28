/* src/include/tlg_game_object016a77b0.h: the task of the job made for one
 * section (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A77B0_H
#define TLG_GAME_OBJECT016A77B0_H

#include "tlg_game_job00d680b0.h"
#include "tlg_game_section0020c570.h"

/* derived name: the task of the job for one section (vtable 0x16a77b0, stored by FUN_0133dc50 with the
 * section behind it, 0x133dd89) */
class Object016a77b0 : public JobTask00d680b0 /* derived name */
{
  public:
    Object016a77b0(Section0020c570 *section) : section(section) {}

    Section0020c570 *section; /* +0x10 */
};

/* the function of the job (func_00a682a0.cpp) */
void FUN_0020c570(Object016a77b0 *task); /* derived name */

#endif
