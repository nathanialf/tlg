/* src/include/tlg_game_debug_task.h: the task's debug registration. derived
 * names throughout. A debug build hands each task's name, its colour, its
 * group and its id to the debug display, by const reference as the debug
 * draws take theirs (tlg_game_debug_draw.h); in the retail build the body is
 * empty (src/game/debug_task.cpp), the link inlines it and the executable
 * keeps no copy of it. Its trace is in the callers of Object016c81c0's
 * constructor (0xd68470): every one computes the three (`mov edx, colour;
 * mov ecx, group; mov r8d, id` before the call: 0x1b73a4..0x1b73ae
 * 0xff00ff00, 16, 306; 0xc3a4b4..0xc3a4be 0xfffaafbe, 4, 933;
 * 0x8e2044..0x8e204e 0xff00ced1, 7, 3278) and the constructor's bytes never
 * read edx, ecx or r8d. */
#ifndef TLG_GAME_DEBUG_TASK_H
#define TLG_GAME_DEBUG_TASK_H

#include "tlg_types.h"

#include "tlg_game_name.h"

void debugRegisterTask(const Name &name, const u32 &colour, const int &group,
                       const int &id); /* derived name */

#endif
