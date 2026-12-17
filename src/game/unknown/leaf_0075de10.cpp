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
 * radius of the position. While the owner of the views does not have bit 0
 * of its flags set, the counted objects the game keeps at +0x238 of its
 * object at +0xa8, under that array's lock, each skipped while null or its
 * int at +0x30 is clear (addWithin in line, 0x75df77 on); otherwise the
 * nodes of the game objects of the type D_5817364 names that are not
 * flagged (bit 0 at +0x5c) and have their int at +0x30 set, gathered under
 * the lock of the type's array into an array of its own, then each node's
 * components and children through FUN_0075d990 */
// NONMATCHING: 78/424, 1863 bytes for 1879, in a mini with leaf_0075d990.cpp and the units of
// its callees, leaf_0139e0d0.cpp and leaf_00ebf3f0.cpp (round 1978S): every block's code is the base's
// but the frame: the base keeps the two references addWithin pushes (rbp-0x78, rbp-0x80) and the
// local array's lock word (rbp-0x70) apart from the lock waits' locals (rbp-0x40 to rbp-0x6c), 0xa8
// bytes against 0x98; here the references share the waits' slots (rbp-0x68, rbp-0x40), and the
// position stays in rbx from the entry where the base spills it with the other arguments
void FUN_0075de10(Array00760920 *out, const Float4A &position, float radius)
{
    Object016a7650 *record = D_57c9390;
    if (!(record->viewOwner()->flags & 1)) {
        Array01343a80<Counted00760920 *> &objects = D_5938c40->unknowna8->objects238;
        objects.lock.lock();
        for (Counted00760920 **object = objects.begin(), **last = objects.end(); object != last;
             ++object) {
            if (!*object || !(*object)->unknown30)
                continue;
            addWithin(out, *object, position, radius);
        }
        objects.lock.unlock();
        return;
    }
    Array01343a80<Ref00503fb0<Object016b9108>> *found =
        record->gameObjects()->types.find(D_5817364);
    if (!found)
        return;
    Array01343a80<Object016b85e0 *> nodes;
    found->lock.lock();
    for (const Ref00503fb0<Object016b9108> *ref = found->begin(), *last = found->end(); ref != last;
         ++ref) {
        GameObjectExt *object = static_cast<GameObjectExt *>(ref->get());
        if ((object->flags5c & 1) || !object->unknown30)
            continue;
        nodes.push(object->node);
    }
    found->lock.unlock();
    for (Object016b85e0 **node = nodes.begin(), **last = nodes.end(); node != last; ++node)
        FUN_0075d990(out, *node, position, radius);
}
