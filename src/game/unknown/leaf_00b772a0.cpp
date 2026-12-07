/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b6c20.h"
#include "tlg_game_object016b85e0.h"

void FUN_00c59ef0(Object016b85e0 *node); /* derived name */

extern const Type00503fb0 *D_5946a58; /* derived name */

/* derived names: the call slot 12 makes with what FUN_009f5540 found */
void FUN_00ce2a80(CommandQueue05938c40 *queue, Held00b772a0 *held, const Float4A *first,
                  const Float4A *second, const Float4A *position, const Float4A *direction,
                  int on); /* derived name */

/* derived names: slot 12 of the vtables at 0x16b6c20 and 0x16b6c98; the
 * last argument is clear bit 1 of the int at +0x68 */
void Object016b6c20::slot12()
{
    FUN_009f5540(&held60, static_cast<Object016b85e0 *>(unknown28));
    Held00b772a0 *held = static_cast<Held00b772a0 *>(held60.get());
    if (held && held->unknown58 && held->unknownb0) {
        Object016b85e0 *node = static_cast<Object016b85e0 *>(unknown28);
        FUN_00ce2a80(D_5938c40->queue, held, &unknown40, &unknown50, &node->unknown120,
                     &node->unknown140, !((unknown68 >> 1) & 1));
    }
}

/* derived names: slot 11 of the vtable at 0x16b6c20 (FUN_00b77080): the
 * component FUN_009f5540 finds in the node into +0x60; without its ints at
 * +0x58 and +0xb0, 0. Else the node is walked up its parents as
 * Object016b6c98's slot 11 walks its own (leaf_00b78ae0.cpp): each
 * component of D_5946a58's type with its ints at +0x58 and +0xb0 and its
 * int at +0xac 1 or 3 tells its listener of the queue's value under the
 * queue's reader count, and when one did, the node is brought up to date
 * (FUN_00c59ef0) under the world's read lock; 1 */
int Object016b6c20::slot11()
{
    FUN_009f5540(&held60, static_cast<Object016b85e0 *>(unknown28));
    Held00b772a0 *held = static_cast<Held00b772a0 *>(held60.get());
    if (!held || !held->unknown58 || !held->unknownb0)
        return 0;
    Object016b85e0 *node = static_cast<Object016b85e0 *>(unknown28);
    if (!node)
        return 1;
    Held00b772a0 *told = 0;
    for (Object016b85e0 *at = node; at; at = at->parent) {
        Object016b9108 *found = at->component(D_5946a58);
        Held00b772a0 *component = static_cast<Held00b772a0 *>(found);
        if (component && component->unknown58 && component->unknownb0 &&
            (component->unknownac | 2) == 3) {
            CommandQueue05938c40 *queue = D_5938c40->queue;
            ReadLock01331c10 *readers = &queue->readers;
            FUN_01331c10(readers);
            if (Listener00b78ae0 *listener = component->listener) {
                Pass00ce9460 pass;
                pass.magnitude = queue->unknown39c;
                pass.unknown4 = 0;
                pass.small = pass.magnitude < 1e-5f;
                pass.unknownc = listener->unknown30;
                listener->slot8(&pass);
            }
            __sync_fetch_and_sub(&readers->count, 1);
            told = component;
        }
    }
    if (told) {
        D_5938c40->world->lockRead();
        FUN_00c59ef0(node);
        D_5938c40->world->unlockRead();
    }
    return 1;
}
