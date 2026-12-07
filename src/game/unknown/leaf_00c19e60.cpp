/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_cache0138e140.h"
#include "tlg_game_object00c19c80.h"

/* derived names: slot 5 of Object00c19c80 (its address at 0x16b7fe8 in its
 * vtable; the functions at 0xa84ba0 and 0xa84d60 jump to it): the step's
 * state is found in the holder's cache under the step's name
 * (FUN_0138e140); in state 0 the state becomes 3 when the step has no name
 * at +0x28 and 1 otherwise; from state 1 FUN_00c1b410 runs, the state
 * becomes the one the step's table at +0x34 gives for it, and FUN_00c1b520
 * runs. Other states do nothing. */
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it (round 513D: cost 195 at the
 * link, over its threshold of 175: one signature changes no row) */
void FUN_00c19e60(Object00c19c80 *machine, Holder00c19e60 *holder) /* derived name */
{
    if (!holder->cache)
        return;
    Item0138e140 *slot = holder->cache->get<Item0138e140>(holder->heap, machine->name);
    if (!slot)
        return;
    if (slot->state != 1) {
        if (slot->state != 0)
            return;
        if (machine->name28.index == 0) {
            slot->state = 3;
            return;
        }
        slot->state = 1;
    }
    FUN_00c1b410(holder, machine, slot);
    slot->state = machine->next[slot->state];
    FUN_00c1b520(holder, machine, slot);
}
