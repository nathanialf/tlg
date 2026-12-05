/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry009683f0.h"

void FUN_00d24260(Node0092d740 *node); /* derived name */
void FUN_00c5a160(Node0092d740 *node); /* derived name */

/* derived name: an entry not yet stopped (flag 0x20 clear) is stopped: its
 * low flags cleared and its node flagged, slot 1 of each of its objects
 * called last first, the int at +0xe0 set and the one at +0xf0 cleared,
 * its node emptied (FUN_00d24260), flagged again and handed to
 * FUN_00c5a160, then the entry marked stopped */
void FUN_0092d740(Entry009683f0 *entry) /* derived name */
{
    if (entry->flags & 0x20)
        return;
    entry->flags &= ~3u;
    entry->node->flags38 |= 1;
    entry->flags &= ~0xcu;
    for (int i = entry->count - 1; i != -1; --i)
        entry->items[i]->slot1();
    entry->unknowne0 = 1;
    entry->unknownf0 = 0;
    Node0092d740 *node = entry->node;
    FUN_00d24260(node);
    node->flags38 |= 1;
    FUN_00c5a160(entry->node);
    entry->flags |= 0x20;
}

/* derived names: the step of one entry: nothing (1) when it is stopped
 * (bit 5) or has no node; while its subject is not ready, the difference
 * of +0xec and +0xe8; with bit 1 set and an id that the source holds, the
 * listeners called with the subject's state and the pending value, which
 * is cleared */
int FUN_0092da90(Entry009683f0 *entry, float step) /* derived name */
{
    const u32 flags = entry->flags;
    if (flags & 0x20)
        return 1;
    if (!entry->node)
        return 1;
    Subject0092da90 *subject = entry->subject;
    if (!(subject->flags24 & 1) || !(subject->flags274 & 2))
        return entry->unknownec - entry->unknowne8;
    if (!(flags & 2))
        return 1;
    const int id = entry->unknownf0;
    if (!id)
        return entry->unknownec - entry->unknowne8;
    entry->unknowne0 = 0;
    if (entry->source->id != id)
        return 1;
    entry->listener->update(subject->state70, entry->pending, step);
    entry->pending = 0;
    if (entry->follower)
        entry->follower->update(entry->subject->state70, step);
    const u32 count = entry->listeners.size();
    for (u32 i = 0; i < count; ++i)
        entry->listeners.at(i)->update(entry->subject->state70, 0, step);
    return 1;
}

/* derived names: an entry running (bit 0 set, bit 5 clear) toggles its
 * source; with bit 1 set it is held while its check says so (the int at
 * +0xe0 set), bit 0 of its node's flags says whether it is held, and an
 * entry not held copies its subject's transform to its node, notifies the
 * objects at +0xc0 and sets bit 1 of the subject's flags */
void FUN_0092dbc0(Entry009683f0 *entry) /* derived name */
{
    if ((entry->flags & 0x21) != 1)
        return;
    entry->source->flags10 ^= 1;
    if (!(entry->flags & 2))
        return;
    if (entry->check->isHeld() == 1)
        entry->unknowne0 = 1;
    entry->node->flags38 = (entry->node->flags38 & ~1) | (entry->unknowne0 != 0);
    if (entry->unknowne0)
        return;
    entry->node->transform = entry->subject->transform;
    const u32 count = entry->notified.size();
    int value = 0;
    for (u32 i = 0; i < count; ++i)
        entry->notified.at(i)->notify(&value);
    entry->subject->flags20 |= 2;
}
