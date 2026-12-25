/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_box00ff2bf0.h"
#include "tlg_game_character00724ca0.h"
#include "tlg_game_log.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b9e98.h"
#include "tlg_game_object016ba2c8.h"
#include "tlg_game_object016ce938.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

extern Object016ce938 *D_582d990; /* derived name: the proxy states' names (leaf_00ad9d20.cpp) */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
/* the point of the world under a place of the main view at a depth (it writes four lanes through
 * its first argument, the last one 1, 0x606e93 to 0x606ecb; func_006151c0.cpp) */
void FUN_006067a0(Float4A &point, int x, int y, float depth); /* derived name */

/* derived name: the records of a character's penetration history, the newest first, each as a box
 * about its three points grown by the character's margin, are tried against the ray under the
 * cursor; the state and the rigid body's name of each one hit are printed.
 * INFERRED: a body of its own, taken in line at its one call. The frame shows its locals: the
 * ray's two points (0x7d8962, 0x7d8992) lie ahead of the object (0x7d8898), which the script
 * function sets before them, and an inlined body's slots are laid ahead of its caller's.
 * The call at 0x7d8b7e hands on a first argument its callee never reads: that it is the state is
 * inferred. */
static void pickPenetrationHistory(lua_State *state, const Object016ac7c8 *character)
{
    const Object016ba2c8 *viewport =
        static_cast<const Object016ba2c8 *>(D_5938c40->viewports[0].get());
    const Object016b9e98 *camera =
        static_cast<const Object016b9e98 *>(D_5938c40->world->Camera.get());
    const int x = D_5938c40->input.cursorX - viewport->xoff;
    const int y = D_5938c40->input.cursorY - viewport->yoff;
    Float4A origin;
    Float4A direction;
    FUN_006067a0(origin, x, y, camera->minz);
    FUN_006067a0(direction, x, y, camera->maxz);

    const Ring00b0c450 &history = character->penetrationHistory;
    for (unsigned i = Ring00b0c450::before(history.next); i != history.next;
         i = Ring00b0c450::before(i)) {
        const Entry00b0c450 &entry = history.entries[i];
        if (!entry.used40)
            continue;

        /* each point's lanes are read as floats of their own (0x7d8a14: eight bytes with no more
         * than a float's alignment, though the ring's points are aligned) */
        const Float4A &a = entry.a.floats();
        const Float4A &b = entry.b.floats();
        const Float4A &c = entry.c.floats();
        Box00ff2bf0 box;
        box.add(a[0], a[1], a[2]);
        box.add(b[0], b[1], b[2]);
        box.add(c[0], c[1], c[2]);
        const float margin = fabsf(character->penetrationMargin);
        /* the margin is the first operand of the sums (0x7d8a93, for z). Not the box's grow(): its
         * amounts are parameters, and the compiler puts the corner ahead of a parameter in the
         * member's own body, as at its other sites (0x1054a84 to 0x1054b52) */
        box.add(margin + box.high.x, margin + box.high.y, margin + box.high.z);
        box.add(box.low.x - margin, box.low.y - margin, box.low.z - margin);

        const float inverseX = 1.0f / direction.x;
        const float inverseY = 1.0f / direction.y;
        const float inverseZ = 1.0f / direction.z;
        const float lowX = (box.low.x - origin.x) * inverseX;
        const float lowY = (box.low.y - origin.y) * inverseY;
        const float lowZ = (box.low.z - origin.z) * inverseZ;
        const float highX = (box.high.x - origin.x) * inverseX;
        const float highY = (box.high.y - origin.y) * inverseY;
        const float highZ = (box.high.z - origin.z) * inverseZ;
        const float nearX = lowX < highX ? lowX : highX;
        const float nearY = lowY < highY ? lowY : highY;
        const float nearZ = lowZ < highZ ? lowZ : highZ;
        const float farX = lowX > highX ? lowX : highX;
        const float farY = lowY > highY ? lowY : highY;
        const float farZ = lowZ > highZ ? lowZ : highZ;
        const float nearXY = nearX > nearY ? nearX : nearY;
        const float farXY = farX < farY ? farX : farY;
        const float enter = nearXY > nearZ ? nearXY : nearZ;
        const float leave = farXY < farZ ? farXY : farZ;
        if (leave >= enter && leave >= 0.0f) {
            FUN_00c831d0(state, "state=%s, hit_rb_name=%s\n",
                         D_582d990->name(entry.state, "<ERROR>"), entry.hitRbName.string());
        }
    }
}

/* the script C function "CharacterColliderPenetrationHistoryPicker" (FUN_001bd010 registers it):
 * the character handed to it has its penetration history tried against the ray under the cursor.
 * Returns 0.
 * NONMATCHING: the ray's last tests stand in another order (0x7d8b17 to 0x7d8b2f); the table's
 * pointer has no once-stored row (0x7d8b46); the loop's end compares with a loaded value, the base
 * with memory (0x7d8ba8). */
int FUN_007d8880(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !isA(object, D_5814e08))
        return 0;
    Object016ac7c8 *character = castCharacter(object);
    pickPenetrationHistory(state, character);
    return 0;
}
