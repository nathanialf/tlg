/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object0134f620.h"

/* derived names: the check list the pointer at 0x581f4b8 holds (the script's
 * "ResetCheckList" hands it to FUN_008db510): two sets, the one in use at
 * +0xe0 and the one before at +0xe4, each a list of names (+0xe8, 0x18
 * bytes apart) and a list of arrays of counted references (+0x118) */
struct Object0581f4b8 /* derived name */
{
    u8 unknown0[0xe0];
    unsigned current;                       /* +0xe0 */
    unsigned previous;                      /* +0xe4 */
    Array05943280<Name> names[2];           /* +0xe8 */
    Array05943280<Object0134f620> lists[2]; /* +0x118 */
};

/* derived name: the other set made current and emptied, its names and its
 * lists, the one in use until now kept as the one before */
void FUN_008db510(Object0581f4b8 *list) /* derived name */
{
    list->previous = list->current;
    list->current = list->current == 1 ? 0 : 1;
    list->names[list->current].clear(0);
    list->lists[list->current].clear();
}
