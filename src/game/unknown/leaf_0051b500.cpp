/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab1d8.h"

/* derived names: where the path is at a point and an offset along it, as
 * FUN_0051e210 returns it (64 bytes through the hidden pointer): a vector
 * at +0x0 (an unaligned store), two words at +0x10 and +0x14, the position
 * at +0x20 (an aligned store) and the direction at +0x30 ((0, 0, 1, 0)
 * without a point) */
struct PathPose0051e210 { /* derived name */
    Float4 unknown0;
    int unknown10;
    int unknown14;
    u8 unknown18[0x8];
    Float4A position;
    Float4 direction;
};

/* derived name: the pose at `offset` along `point` (0x2e6 bytes, not
 * written; `ahead` when the distance it stands for is not negative) */
PathPose0051e210 FUN_0051e210(Object016ab1d8 *path, PathPoint0051b980 *point, float offset,
                              int ahead);

/* derived name: the point `distance` from the path's current one (+0x270,
 * at +0x278 along it) by the points' lengths, `offset` where on its length;
 * past the tail 0 with `offset` measured from the tail's start, before the
 * head 0 with `offset` what is left */
static PathPoint0051b980 *pointAtLength(Object016ab1d8 *path, float distance, float &offset)
{
    PathPoint0051b980 *point = path->unknown270;
    offset = 0.0f;
    if (!point)
        return 0;
    float along = distance + path->unknown278;
    if (along == 0.0f)
        return point;
    if (along > 0.0f) {
        for (; point; point = point->next0) {
            if (!(along > point->length10)) {
                offset = along;
                return point;
            }
            along -= point->length10;
        }
        offset = along + path->tail288->length10;
        return 0;
    }
    along = -along;
    for (point = point->previous8; point; point = point->previous8) {
        if (!(along > point->length10)) {
            offset = point->length10 - along;
            return point;
        }
        along -= point->length10;
    }
    offset = along;
    return 0;
}

/* derived name: the same by the points' steps (+0x14), the offset scaled to
 * the point's length; 0 and an offset of 0 when the points end first */
static PathPoint0051b980 *pointAtStep(Object016ab1d8 *path, float distance, float &offset)
{
    PathPoint0051b980 *point = path->unknown270;
    offset = 0.0f;
    if (!point)
        return 0;
    float along = distance + path->unknown278;
    if (along == 0.0f)
        return point;
    if (along > 0.0f) {
        for (; point; point = point->next0) {
            if (!(along > point->step14)) {
                offset = along / point->step14 * point->length10;
                return point;
            }
            along -= point->step14;
        }
        return 0;
    }
    along = -along;
    for (point = point->previous8; point; point = point->previous8) {
        if (!(along > point->step14)) {
            offset = (1.0f - along / point->step14) * point->length10;
            return point;
        }
        along -= point->step14;
    }
    return 0;
}

/* derived name: the path's debug draw while bit 0 of DebugDraw is set: the
 * poses at its rests behind and ahead (FUN_0051e210), the poses every 2
 * along its length ahead, by lengths and by steps, then its points from the
 * head and from the current one. The drawing itself (in `colour`, with
 * `flags`) is compiled out of this build: the poses are still made and the
 * points still walked (the poses are the draw's, unused here). */
// NONMATCHING: 99/260 single-unit, 1115 bytes against 1147 (round 1571B, 3 compiles): every block,
// call, walk and frame slot is the base's (four 64-byte poses, named, so each keeps its slot; the
// loop's `distance >= 0` read after the walk, as the base sets ebx after it). Left: (1) registers:
// the path in rbx and the loop's flag in r12 where the base has r12 and rbx (each [r12+disp] a
// byte longer: the 32 bytes), the stack guard's address kept in r13 in the base; here InstCombine
// folds each closing walk's two loads into a load of a phi of addresses (FoldPHIArgLoadIntoPHI:
// the walk from +0x270 keeps `lea r13, [rbx+0x270]` across the loop), where the base loads the
// first point before an unrotated loop (`mov rax, [r12+0x280]; jmp` to the test); (2) DebugDraw
// read whole (`mov eax, [r12+0x2ac]; test al, 1`) where the build tests the byte in memory. Both
// say the base's loads had a second use when InstCombine ran (the compiled-out draws').
void FUN_0051b500(Object016ab1d8 *path, u32 colour, u32 flags)
{
    if (!(path->DebugDraw & 1))
        return;
    float offset;
    PathPoint0051b980 *point = pointAtLength(path, -path->BackRest, offset);
    const PathPose0051e210 behind = FUN_0051e210(path, point, offset, -path->BackRest >= 0.0f);
    point = pointAtLength(path, path->FrontRest, offset);
    const PathPose0051e210 ahead = FUN_0051e210(path, point, offset, path->FrontRest >= 0.0f);
    for (float distance = 2.0f; distance <= path->FrontLen; distance += 2.0f) {
        point = pointAtLength(path, distance, offset);
        const PathPose0051e210 byLength = FUN_0051e210(path, point, offset, distance >= 0.0f);
        point = pointAtStep(path, distance, offset);
        const PathPose0051e210 byStep = FUN_0051e210(path, point, offset, distance >= 0.0f);
    }
    for (PathPoint0051b980 *each = path->head280; each; each = each->next0) {
        /* each point drawn (compiled out) */
    }
    for (PathPoint0051b980 *each = path->unknown270; each; each = each->next0) {
        /* each point from the current one drawn (compiled out) */
    }
}
