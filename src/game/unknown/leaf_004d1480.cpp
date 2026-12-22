/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_birdstates057d8e74.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_object016aa4d0.h"
#include "tlg_game_smallanimalnavipointmanager.h"
#include "tlg_game_object016b85e0.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived name: the game's record (the pointer at 0x57c9390) as slot 8
 * sees it: the object at +0xc8, whose array at +0xf8 holds this one */
struct Game004d1480 { /* derived name */
    u8 unknown0[0xc8];
    SmallAnimalNaviPointManager *list; /* +0xc8 */
};

extern Game004d1480 *D_57c9390;

/* derived name: slot 8 (its pointer at 0x16aa520): each of the two nodes,
 * when set, handed to FUN_00c57220, then both emptied by compare-and-swap;
 * the object taken out of the game's list (found by its pointer, the rest
 * moved down), and the base's slot 8 (FUN_005016d0, a tail call) */
void Object016aa4d0::slot8()
{
    if (held478.get())
        FUN_00c57220(held478.get());
    if (held480.get())
        FUN_00c57220(held480.get());
    held478.clear();
    held480.clear();
    Array05943280<Object016aa4d0 *> &objects = D_57c9390->list->objectsf8;
    objects.removeAt(objects.indexOf(this));
    Object016aaa40::slot8();
}

/* derived names: the bird's four flying states (func_004dc9e0.cpp makes
 * them: BRD_fly_start, BRD_fly_end, BRD_fly_loop, BRD_fly_loop_gliding), and
 * the type of the nodes' components slot 26 marks */
extern Name D_57d8e5c;
extern Name D_57d8e60;
extern Name D_57d8e94;
extern Name D_57d8e98;
extern Type00503fb0 *D_581b510;

// NONMATCHING: FUN_004d1f80, 735 of 735 bytes, 177 of 191 instructions in a mini with its callees' units
// (round 2250C, 4 compiles): every block, call, constant and frame slot the base's. Left, in the first two
// of the three component searches: the found pointer is rdx and the components' pointer rsi in the base,
// swapped here. The two ranges have the same size in slots here (480), and greedy takes the lower register
// number first; the base's found pointer is at least one slot longer. The same swap stands at every draft
// that uses the found pointer once, untested, right after the drop (FUN_008d3550).
/* derived name: slot 26 (its pointer at 0x16aa5b0): nothing while bit 2
 * of +0x4bc is set; the sensor given the range and the filter, slots 29
 * and 30 run, then the first component of the type D_581b510 points to
 * marked on the node at +0x480; the node at +0x478 made a child of the
 * object's node when it has no parent, its component unmarked in the
 * flying states and given the flag at +0x460 in the standing and the
 * walking ones */
void Object016aa4d0::slot26(float step)
{
    if (debugFlags & 4)
        return;
    if (sensor1a0.get()) {
        if (sensor1a0.get()->scale.x != naviSensorRangeR)
            sensor1a0.get()->setScale(
                Float4A(naviSensorRangeR, naviSensorRangeR, naviSensorRangeR, 1.0f));
        if (!(*sensor1a0.get()->slot15() == naviSensorFilter))
            sensor1a0.get()->slot25(naviSensorFilter);
    }
    slot29(step);
    slot30(step);
    bool onGround = false;
    if (isStandState(playingAnimState) || isMoveState(playingAnimState))
        onGround = true;
    bool flying = false;
    if (playingAnimState == D_57d8e5c || playingAnimState == D_57d8e94 ||
        playingAnimState == D_57d8e98 || playingAnimState == D_57d8e60)
        flying = true;
    if (held480.get())
        static_cast<GameObjectExt *>(held480.get()->component(D_581b510))->flags5c |= 1;
    if (!held478.get())
        return;
    if (!held478.get()->parent)
        FUN_00c55dd0(held478.get(), node, 0);
    if (flying)
        static_cast<GameObjectExt *>(held478.get()->component(D_581b510))->flags5c &= ~1;
    if (onGround) {
        bool flag = flight3d0.unknown90;
        GameObjectExt *component =
            static_cast<GameObjectExt *>(held478.get()->component(D_581b510));
        if (flag)
            component->flags5c |= 1;
        else
            component->flags5c &= ~1;
    }
}
