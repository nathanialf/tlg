/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_aimslot00fef530.h"

/* derived name: a point taken out of a node's space: turned by the node's
 * rotation, its position added */
static inline AxisValue01353470 pointOutOf(const Float4A &position, const Rotation &rotation,
                                           const Float4A &point)
{
    Float4A moved(point.unaligned());
    FUN_0134b990(&rotation.xyzw, &moved);
    const float x = moved.x + position.x;
    const float y = moved.y + position.y;
    const float z = moved.z + position.z;
    moved.x = x;
    moved.y = y;
    moved.z = z;
    return moved;
}

/* derived name: a direction taken out of a node's space, read back through the
 * pointer the call returns (0xff4ba6) */
static inline Float4A directionOutOf(const Rotation &rotation, const Float4A &direction)
{
    Float4A turned(direction.unaligned());
    return Float4A(FUN_0134b990(&rotation.xyzw, &turned)->unaligned());
}

/* derived name: a contact taken out of a node's space: a copy of it (the
 * second end and the normal copied together first, 0xff4a43), then its three
 * vectors each made again from the contact given (0xff4a3c, 0xff4af6,
 * 0xff4b95). In a file of its own: its body was compiled by itself, the
 * result still in memory when that copy was made one 32-byte move, and came
 * into its eight callers at the link (FUN_00ff1940, FUN_00ff2bf0,
 * FUN_00ff49d0, FUN_01002ae0 and their copies in the other unit). */
Contact00ff5660 contactOutOf(const Float4A &position, const Rotation &rotation,
                             const Contact00ff5660 &contact)
{
    Contact00ff5660 placed(contact);
    placed.from = pointOutOf(position, rotation, contact.from);
    placed.to = pointOutOf(position, rotation, contact.to);
    placed.normal = directionOutOf(rotation, contact.normal);
    return placed;
}
