/* src/include/tlg_game_names057d3430.h: the search of a list of six names
 * (func_003f6c20.cpp, the list's own file; game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_NAMES057D3430_H
#define TLG_GAME_NAMES057D3430_H

#include "tlg_game_name.h"

/* the place of a name among the list's six, `listed` set when it is there and
 * left as it was when it is not. FUN_00aba840 reads a table at the place
 * (`mov ecx, 0` to `mov ecx, 5` before each compare, 0xabab60 to 0xababaa,
 * then `cmp [rax+rcx*4], esi` on the found way only). No address of its own:
 * the link inlines it at all three of its users. */
int findListedName(const Name &name, bool *listed); /* derived name */

/* whether a name is one of the list's six: all that FUN_00aba0f0 (0xaba1cc
 * to 0xaba20c, `mov dl, 1`) and FUN_003f4c10 (0x3f5142 to 0x3f518e, `mov
 * r8d, 1`) ask */
inline bool isListedName(const Name &name) /* derived name */
{
    bool listed = false;
    findListedName(name, &listed);
    return listed;
}

#endif
