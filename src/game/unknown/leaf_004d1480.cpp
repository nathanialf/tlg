/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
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

/* derived names: the animation states slot 26 tests (func_004dc9e0.cpp
 * makes them), and the type of the nodes' components it marks */
extern Name D_57d8e5c;
extern Name D_57d8e60;
extern Name D_57d8e74;
extern Name D_57d8e78;
extern Name D_57d8e7c;
extern Name D_57d8e80;
extern Name D_57d8e84;
extern Name D_57d8e88;
extern Name D_57d8e8c;
extern Name D_57d8e90;
extern Name D_57d8e94;
extern Name D_57d8e98;
extern Type00503fb0 *D_581b510;

// NONMATCHING: FUN_004d1f80, 703 of 735 bytes in a mini with func_00503fb0.cpp (3 compiles): the base flattens the
// four state compares of `cleared` into setcc's after `listed`'s branch chain is closed (`xor r12d, r12d; jmp;
// mov r12b, 1`), here the two chains interleave; then the step's spill sits before the sensor's null test. Next:
// how SimplifyCFG takes the `cleared` chain after the `listed` phi.
/* derived name: slot 26 (its pointer at 0x16aa5b0): nothing while bit 2
 * of +0x4bc is set; the sensor given the range and the filter, slots 29
 * and 30 run, then the first component of the type D_581b510 points to
 * marked on the node at +0x480; the node at +0x478 made a child of the
 * object's node when it has no parent, its component unmarked in four
 * animation states and given the flag at +0x460 in eight others */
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
    slot29();
    slot30(step);
    bool listed = D_57d8e74 == playingAnimState || D_57d8e78 == playingAnimState ||
                  D_57d8e7c == playingAnimState || D_57d8e80 == playingAnimState ||
                  D_57d8e84 == playingAnimState || playingAnimState == D_57d8e88 ||
                  playingAnimState == D_57d8e8c || playingAnimState == D_57d8e90;
    bool cleared = playingAnimState == D_57d8e5c || playingAnimState == D_57d8e94 ||
                   playingAnimState == D_57d8e98 || playingAnimState == D_57d8e60;
    if (held480.get())
        static_cast<GameObjectExt *>(held480.get()->component(D_581b510))->flags5c |= 1;
    if (!held478.get())
        return;
    if (!held478.get()->parent)
        FUN_00c55dd0(held478.get(), node, 0);
    if (cleared)
        static_cast<GameObjectExt *>(held478.get()->component(D_581b510))->flags5c &= ~1;
    if (listed) {
        bool flag = flight3d0.unknown90;
        GameObjectExt *component =
            static_cast<GameObjectExt *>(held478.get()->component(D_581b510));
        if (flag)
            component->flags5c |= 1;
        else
            component->flags5c &= ~1;
    }
}
