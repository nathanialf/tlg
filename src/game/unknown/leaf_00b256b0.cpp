/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b5608.h"

/* derived names: every connection of the tile's faces that leads into the
 * target tile unlinked from its face's chain and returned to the tile's free
 * connections. The target's index is taken from its reference (the
 * generation and the index packed with the mesh's bit counts and unpacked
 * again); a connection whose side is 0xff is inside the tile and kept.
 * Called from FUN_00b26d00 (the tile's release). */
static const u32 kNullLink = 0xffffffff; /* derived name */

void Table016b5608::detachConnectionsInto(Entry016b5608 *tile, Entry016b5608 *target)
{
    if (!tile || !target)
        return;

    const u32 targetIndex = tileIndexOf(referenceOf(target));

    for (int i = 0; i < tile->info->faceCount; ++i) {
        Face016b5608 *face = &tile->faces[i];
        u32 link = face->connectionHead;
        u32 previous = kNullLink;
        while (link != kNullLink) {
            if (tile->connections[link].side != 0xff &&
                tileIndexOf(tile->connections[link].target) == targetIndex) {
                const u32 next = tile->connections[link].next;
                if (previous == kNullLink)
                    face->connectionHead = next;
                else
                    tile->connections[previous].next = next;
                tile->connections[link].next = tile->freeConnection;
                tile->freeConnection = link;
                link = next;
            } else {
                previous = link;
                link = tile->connections[link].next;
            }
        }
    }
}
