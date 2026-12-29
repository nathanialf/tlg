/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry00968ef0.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object01388080.h"

int FUN_00958ef0(Object009597e0 *self, int unknown, int unknown2); /* derived name: not written */

/* derived names: an entry brought up for a node, 0 without one or where a check of it answers 0: its
 * target handed the entry's ints and the number of entries from it on, set up by FUN_00958ef0, added
 * to the node under the world's write lock, two words given by the object at +0x98 and FUN_009597e0
 * run on it. An entry that is up already (bit 0 of +0xe4) has the number handed on and its bits 2 and
 * 3 cleared. Returns 1. */
// NONMATCHING: 131 of 134 instructions, 579 bytes of 579, 5 bytes differing, in a mini of 7 units.
// The base reads the target ahead of the value it is handed (0x92d58d, 0x92d592), here the value
// is read first.
int FUN_0092d4f0(Entry00968ef0 *entry, Node00968ef0 *node, u32 remaining) /* derived name */
{
    if (!node)
        return 0;
    entry->node30 = node;
    if (entry->flagse4 & 1) {
        if (entry->target)
            entry->target->unknownf8 = remaining;
        entry->flagse4 &= ~0xcu;
        return 1;
    }
    entry->unknowne0 = 1;
    entry->unknownf0 = 0;
    const unsigned count = entry->checks.size();
    for (unsigned i = 0; i < count; ++i) {
        if (!entry->checks.at(i)->slot0(entry))
            return 0;
    }
    if (entry->checkd8 && !entry->checkd8->slot0())
        return 0;
    entry->target->unknown1fc = entry->unknown1c;
    if (!FUN_00958ef0(entry->target, entry->unknownf8, entry->node30->unknown498))
        return 0;
    entry->target->unknownf8 = remaining;
    Node00968ef0 *parent = entry->node30;
    Object009597e0 *target = entry->target;
    D_5938c40->world->lockWrite();
    parent->slot5(target);
    D_5938c40->world->unlockWrite();
    const Record009597e0 *record = entry->target->unknown178;
    const int word2c0 = entry->counter98->slot3();
    if (record->target)
        record->target->unknown2c0 = word2c0;
    const int word2cc = entry->counter98->slot4();
    if (record->target)
        record->target->unknown2cc = word2cc;
    FUN_009597e0(entry->target);
    entry->flagse4 = (entry->flagse4 & ~0x2cu) | 3;
    entry->unknownf4 = entry->node30->held260->unknown64 == 1;
    return 1;
}
