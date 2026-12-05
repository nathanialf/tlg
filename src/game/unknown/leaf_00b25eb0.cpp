/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

#include "tlg_game_object016b5608.h"

/* derived names: the shortcuts of the target tile whose far end lies on the
 * side that faces this tile (the side turned round, 0xff for the tile
 * itself), whose own face is joined to the mesh, and whose far end has a
 * face of this tile within its radius across: the face's second point moved
 * to the nearest point found, a connection from the shortcut's face to the
 * face found, and for a shortcut taken both ways one back from that face.
 * Called by FUN_00b27350. */
void Table016b5608::joinShortcutEnds(Entry016b5608 *tile, Entry016b5608 *target, int side)
{
    if (!tile)
        return;

    const u8 facing = side == -1 ? 0xff : static_cast<u8>((side + 4) & 7);

    for (int i = 0; i < target->info->shortcutCount; ++i) {
        Shortcut016b5608 *shortcut = &target->shortcuts[i];
        if (shortcut->side != facing)
            continue;

        Face016b5608 *face = &target->faces[shortcut->face];
        if (face->connectionHead == ~0u)
            continue;

        const float *end = &shortcut->ends[3];
        float nearest[3];
        const u32 ref = findNearestFace(tile, end, shortcut->radius, target->info->climb,
                                        shortcut->radius, nearest);
        if (!ref)
            continue;
        const float dx = nearest[0] - end[0];
        const float dz = nearest[2] - end[2];
        if (dx * dx + dz * dz > shortcut->radius * shortcut->radius)
            continue;

        float *point = &target->points[face->vertices[1] * 3];
        point[0] = nearest[0];
        point[1] = nearest[1];
        point[2] = nearest[2];

        const u32 index = takeConnection(target);
        if (index != ~0u) {
            Connection016b5608 *connection = &target->connections[index];
            connection->target = ref;
            connection->edge = 1;
            connection->side = facing;
            connection->rangeLow = connection->rangeHigh = 0;
            connection->next = face->connectionHead;
            face->connectionHead = index;
        }

        if (shortcut->flags & 1) {
            const u32 back = takeConnection(tile);
            if (back != ~0u) {
                const u16 landing = static_cast<u16>(faceIndexOf(ref));
                Face016b5608 *landingFace = &tile->faces[landing];
                Connection016b5608 *connection = &tile->connections[back];
                connection->target = referenceOf(target) | shortcut->face;
                connection->edge = 0xff;
                connection->side = static_cast<u8>(side);
                connection->rangeLow = connection->rangeHigh = 0;
                connection->next = landingFace->connectionHead;
                landingFace->connectionHead = back;
            }
        }
    }
}
