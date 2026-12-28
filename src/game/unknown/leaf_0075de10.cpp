/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00760920.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_within0075d990.h"

/* derived name: the type whose game objects FUN_0075de10 gathers from
 * (func_007606f0.cpp) */
extern Name D_5817364;

/* derived names: gathers into `out` references to the objects within the
 * radius of the position. While the owner of the views has bit 0 of its
 * flags set, the nodes of the game objects of the type D_5817364 names that
 * are not flagged (bit 0 at +0x5c) and have their int at +0x30 set,
 * gathered under the lock of the type's array into an array of its own,
 * then each node's components and children through FUN_0075d990;
 * otherwise the counted objects the game keeps at +0x238 of its object at
 * +0xa8, under that array's lock, each skipped while null or its int at
 * +0x30 is clear, measured as FUN_0075d990's addWithin measures (written
 * here, 0x75df77 on: the two references the loop pushes are temporaries of
 * this function, without lifetime markers, so they keep slots of their own,
 * rbp-0x78 and rbp-0x80, where an inlined helper's would share the lock
 * waits' slots). The by-type branch comes first: its array's lock word is
 * the frame's slot above the references (rbp-0x70) */
// NONMATCHING: 28/425 (by count), 1879 bytes and the frame (0xa8) as the base, in a mini with
// leaf_0075d990.cpp and the units of its callees, src/game/joints.cpp, leaf_0139e0d0.cpp and
// leaf_00ebf3f0.cpp (round 1980S): one register class from the entry: the base keeps the stack
// guard's address in rbx (0x75de24) and spills the position from rsi in each path (0x75de5b); here
// the position is copied to rbx at the entry and the guard's address reloaded at the exit, and the
// node loop spills rsi once more (rbp-0xc0)
void FUN_0075de10(Array00760920 *out, const Float4A &position, float radius)
{
    Object016a7650 *record = D_57c9390;
    if (record->viewOwner()->flags & 1) {
        Array01343a80<Ref00503fb0<Object016b9108>> *found =
            record->gameObjects()->types.find(D_5817364);
        if (!found)
            return;
        Array01343a80<Object016b85e0 *> nodes;
        found->lock.lock();
        for (const Ref00503fb0<Object016b9108> *ref = found->begin(), *last = found->end();
             ref != last; ++ref) {
            GameObjectExt *object = static_cast<GameObjectExt *>(ref->get());
            if ((object->flags5c & 1) || !object->unknown30)
                continue;
            nodes.push(object->node);
        }
        found->lock.unlock();
        for (Object016b85e0 **node = nodes.begin(), **last = nodes.end(); node != last; ++node)
            FUN_0075d990(out, *node, position, radius);
        return;
    }
    Array01343a80<Counted00760920 *> &objects = D_5938c40->unknowna8->objects238;
    objects.lock.lock();
    for (Counted00760920 **object = objects.begin(), **last = objects.end(); object != last;
         ++object) {
        if (!*object || !(*object)->unknown30)
            continue;
        Counted00760920 *counted = *object;
        if (radius < 0.0f) {
            out->push(Ref00503fb0<Counted00760920>(counted));
            continue;
        }
        s16 index = -1;
        Skeleton0148a5e0 skeleton = {0};
        if (Object016b85e0 *owner = FUN_00d500c0(counted)) {
            skeleton.model = FUN_00ca2f80(owner);
            if (skeleton.model)
                index = skeleton.jointIndex(D_5817360);
        }
        const Object016b85e0 *from =
            index < 0 ? counted->node : skeleton.model->joints.at(index).get();
        const float x = position.x - from->unknown120.x;
        const float y = position.y - from->unknown120.y;
        const float z = position.z - from->unknown120.z;
        if (sqrtf(x * x + y * y + z * z) < radius)
            out->push(Ref00503fb0<Counted00760920>(counted));
    }
    objects.lock.unlock();
}
