/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b5608.h"
#include "tlg_game_navvector.h"

/* derived names: the two end points of the edge through which one face
 * leads into the next. The connection from the first face to the second is
 * found in its chain (none: 0x80000008); a face of kind 1 (the two top bits
 * of its kind byte) has a single point, the connection's corner, taken for
 * both ends, from the first face when it is of that kind (searched again)
 * or else from the second (searched from its side); otherwise the ends are
 * the edge's two corners, cut to the connection's range (two bytes, 0 to
 * 255 the whole edge) when the connection leaves the tile. 0x40000000 on
 * success. The module dropped an unused first argument. Called from
 * FUN_00912740 and FUN_009174c0. */
static const u32 kNoConnection = 0xffffffff; /* derived name */
static const u32 kFound = 0x40000000;        /* derived name */
static const u32 kNotConnected = 0x80000008; /* derived name */
static const int kSinglePointKind = 1;       /* derived name */

static inline int faceKind(const Face016b5608 *face) /* derived name */
{
    return face->kindBits >> 6;
}

u32 FUN_00906a30(u32 from, const Face016b5608 *fromFace, const Entry016b5608 *fromTile, u32 to,
                 const Face016b5608 *toFace, const Entry016b5608 *toTile, float *left,
                 float *right) /* derived name */
{
    const Connection016b5608 *connection = 0;
    for (u32 i = fromFace->connectionHead; i != kNoConnection; i = fromTile->connections[i].next) {
        if (fromTile->connections[i].target == to) {
            connection = &fromTile->connections[i];
            break;
        }
    }
    if (!connection)
        return kNotConnected;

    if (faceKind(fromFace) == kSinglePointKind) {
        for (u32 i = fromFace->connectionHead; i != kNoConnection;
             i = fromTile->connections[i].next) {
            if (fromTile->connections[i].target == to) {
                const int corner = fromTile->connections[i].edge;
                navCopyPoint(left, &fromTile->points[fromFace->vertices[corner] * 3]);
                navCopyPoint(right, &fromTile->points[fromFace->vertices[corner] * 3]);
                return kFound;
            }
        }
        return kNotConnected;
    }

    if (faceKind(toFace) == kSinglePointKind) {
        for (u32 i = toFace->connectionHead; i != kNoConnection; i = toTile->connections[i].next) {
            if (toTile->connections[i].target == from) {
                const int corner = toTile->connections[i].edge;
                navCopyPoint(left, &toTile->points[toFace->vertices[corner] * 3]);
                navCopyPoint(right, &toTile->points[toFace->vertices[corner] * 3]);
                return kFound;
            }
        }
        return kNotConnected;
    }

    const int start = fromFace->vertices[connection->edge];
    const int end =
        fromFace->vertices[(connection->edge + 1) % static_cast<int>(fromFace->cornerCount)];
    navCopyPoint(left, &fromTile->points[start * 3]);
    navCopyPoint(right, &fromTile->points[end * 3]);

    if (connection->side != 0xff) {
        if (connection->rangeLow != 0 || connection->rangeHigh != 255) {
            const float scale = 1.0f / 255.0f;
            const float low = connection->rangeLow * scale;
            const float high = connection->rangeHigh * scale;
            navInterpolate(left, &fromTile->points[start * 3], &fromTile->points[end * 3], low);
            navInterpolate(right, &fromTile->points[start * 3], &fromTile->points[end * 3], high);
        }
    }
    return kFound;
}
