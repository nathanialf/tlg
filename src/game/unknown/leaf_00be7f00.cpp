/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b8bb0.h"
#include "tlg_game_object016c8000.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_readlock.h"

/* derived names: the object at 0x5938c40 as slot 13 sees it: the record at
 * +0xb8 whose heap at +0xd0 gives the component's block */
struct Record05938c40_b8 { /* derived name */
    u8 unknown0[0xd0];
    Owner05943280 *heap; /* +0xd0 */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0xb8];
    Record05938c40_b8 *unknownb8; /* +0xb8 */
};

extern Object05938c40 *D_5938c40;

/* derived names: how many heaps the table at 0x5943280 holds (0x400 at
 * most), read under the reader lock at 0x5945290 (FUN_00be7f00, and the
 * table's constructor FUN_00c9cd10 under the same lock) */
extern int D_5945288;
extern ReadLock01331c10 D_5945290;

/* the type of a group of nodes (leaf_00ca2f80.cpp) */
extern const Type00503fb0 *D_5948b00; /* derived name */

/* derived names: once, while the table has room: a heap of the component's
 * own, sized for the joints of the node's model (32 without one; a group's
 * children stand for them) at 3 KiB each and for 128 bytes for each of the
 * graph's nodes (64 KiB without a graph), rounded up to 16 KiB, its block
 * from the game's heap, made under the registry's lock and put in at +0x180 */
void Object016c8000::slot13()
{
    if (heap.get())
        return;
    FUN_01331c10(&D_5945290);
    const int heaps = D_5945288;
    __sync_fetch_and_sub(&D_5945290.count, 1);
    if (heaps >= 0x400)
        return;
    Owner05943280 *parent = D_5938c40->unknownb8->heap;
    unsigned joints = 32;
    if (Object016b85e0 *owner = node) {
        Object016b9108 *object = asModel(owner);
        Object016b85e0 *group = ::isKindOf(owner->type, D_5948b00) ? owner : 0;
        if (object) {
            if (Model0148a5e0 *model = FUN_00ca2f80(object))
                joints = model->joints.size();
        } else if (group) {
            joints = group->children.size();
        }
    }
    jointCount = joints;
    unsigned graphBytes = 0x10000;
    if (AnimationGraph *nodes = graph.get())
        graphBytes = nodes->nodes.size() * 128;
    const unsigned size = (joints * 3 * 1024 + graphBytes + 0x3fff) & ~0x3fffu;
    void *block = 0;
    if (size)
        block = parent->slot4(size, 0x20, 1);
    D_5945a38->lock201028.lock();
    Object016b8bb0 *own = new Object016b8bb0(name.string());
    FUN_00c9e680(own, block, size);
    heap.set(own);
    D_5945a38->lock201028.unlock();
}
