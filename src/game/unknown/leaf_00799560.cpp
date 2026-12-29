/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ad7a0.h"

/* derived names: FUN_00755d60 and FUN_007563b0, not traced: the body's part
 * at +0x4f80 and its tracker at +0x4fe0 given the record found, the turn
 * and the point (FUN_00755d60 also the first link's value at +0x120, as its
 * fifth and its last argument) */
void FUN_00755d60(Part00799560 *part, TrackerC00799560 *tracker, int index,
                  PathPoint00b0bbf0 *record, const Float4A &offset, const Float4A &turn,
                  const Float4A &point, const Float4A &offset2); /* derived name */
void FUN_007563b0(Part00799560 *part, TrackerC00799560 *tracker, const Float4A &turn,
                  const Float4A &point); /* derived name */

/* derived names: slot 17 of the vtable at 0x16ad7a0: the record of the
 * body's part at +0x4f80 that holds the first link's object and value is
 * handed, with the pose's rotation turned by the body's and the
 * pose's point moved by the body's (the body read again), to
 * FUN_00755d60 and then FUN_007563b0; the int at +0x170 goes to the body's
 * tracker at +0x4fe0, which is cleared when the link's object has a zero
 * at +0x58 */
void Object016ad7a0::slot17(Pose0077bac0 *pose)
{
    CustomProxyExt *body = unknown68;
    /* both addresses are made ahead of the search (0x7995ad, 0x7995b4) and
     * kept over the calls (-0x58, -0x60) */
    Part00799560 &part = body->part4f80;
    TrackerC00799560 &tracker = part.tracker;
    const int index = part.way.indexOfSupport(link100.unknown0, link100.held8.get());
    if (index != -1) {
        PathPoint00b0bbf0 &record = part.way.edges[index];
        Quaternion turn;
        FUN_013439c0(&turn.xyzw, &pose->rotationd0.xyzw, &body->rotDelta.xyzw);
        const Float4A point = pose->pointe0 + Vector0077bac0(unknown68->posDelta);
        FUN_00755d60(&part, &tracker, index, &record, link100.unknown20, turn.xyzw, point,
                     link100.unknown20);
        FUN_007563b0(&part, &tracker, turn.xyzw, point);
    }
    tracker.values.unknown68 = unknown170;
    if (link100.held8.get() && link100.held8.get()->unknown58 == 0)
        tracker.reset();
}
