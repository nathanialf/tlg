/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"

/* derived names: a list of names and its count */
struct NameList00c0e5b0 { /* derived name */
    Name *names;          /* +0x0 */
    u32 count;            /* +0x8 */
};

/* derived names: up to 32 names taken from a list, or the one at a chosen
 * index of it when the index is not negative */
struct NameSlots00c0e5b0 { /* derived name */
    Name *names;           /* +0x0 */
    int selected;          /* +0x8 */
};

/* derived name: the slots set from a list: the chosen name into the first
 * slot, or else the list's first 32 names copied and the slots past the
 * list's count emptied */
void FUN_00c0e5b0(NameSlots00c0e5b0 *slots, const NameList00c0e5b0 *list)
{
    if (slots->selected >= 0) {
        slots->names[0] = list->names[slots->selected];
        return;
    }
    u32 count = list->count;
    u32 copied = count < 32 ? count : 32;
    for (int i = 0; i < copied; ++i)
        slots->names[i] = list->names[i];
    for (u32 i = count; i < 32; ++i)
        slots->names[i].release();
}
