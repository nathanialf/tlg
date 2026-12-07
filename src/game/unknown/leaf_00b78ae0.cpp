/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b6c98.h"
#include "tlg_game_object016b85e0.h"

class Node00c59ef0; /* leaf_00c59ef0.cpp */

void FUN_00c59ef0(Node00c59ef0 *node); /* derived name */

extern const Type00503fb0 *D_5946a58; /* derived name */

/* derived names: slot 11 of the vtable at 0x16b6c98: with the int at
 * +0x6c, the node and the node held at +0x70 there, each walked up its
 * parents for the component of D_5946a58's type; each one with its ints at
 * +0x58 and +0xb0 and its int at +0xac 1 or 3 tells its listener of the
 * queue's value under the queue's reader count, and when one did, the
 * walked node is brought up to date (FUN_00c59ef0) under the world's read
 * lock; then FUN_00b78360 and the node's slot 7; 1, else 0 */
// NONMATCHING: 175/209 in a mini with func_00503fb0.cpp (isKindOf inlined), 870 vs 869 bytes: the
// first walk equal; the second walk's registers rotated (the base keeps the node in r15, the held
// component in r14 and the one told in r12; here r12, r15, r14) and one nop a byte longer. Next: the
// second walk as the same inlined body as the first (a helper the base inlines twice) or a fresh
// variable for the one told
int Object016b6c98::slot11()
{
    if (!unknown6c)
        return 0;
    Object016b85e0 *node = static_cast<Object016b85e0 *>(unknown28);
    if (!node)
        return 0;
    Object016b85e0 *other = static_cast<Object016b85e0 *>(held70.get());
    if (!other)
        return 0;
    Held00b772a0 *told = 0;
    for (Object016b85e0 *at = node; at; at = at->parent) {
        Object016b9108 *found = at->component(D_5946a58);
        Held00b772a0 *held = static_cast<Held00b772a0 *>(found);
        if (held && held->unknown58 && held->unknownb0 && (held->unknownac | 2) == 3) {
            CommandQueue05938c40 *queue = D_5938c40->queue;
            ReadLock01331c10 *readers = &queue->readers;
            FUN_01331c10(readers);
            if (Listener00b78ae0 *listener = held->listener) {
                Pass00ce9460 pass;
                pass.magnitude = queue->unknown39c;
                pass.unknown4 = 0;
                pass.small = pass.magnitude < 1e-5f;
                pass.unknownc = listener->unknown30;
                listener->slot8(&pass);
            }
            __sync_fetch_and_sub(&readers->count, 1);
            told = held;
        }
    }
    if (told) {
        D_5938c40->world->lockRead();
        FUN_00c59ef0(reinterpret_cast<Node00c59ef0 *>(node));
        D_5938c40->world->unlockRead();
    }
    told = 0;
    for (Object016b85e0 *at = other; at; at = at->parent) {
        Object016b9108 *found = at->component(D_5946a58);
        Held00b772a0 *held = static_cast<Held00b772a0 *>(found);
        if (held && held->unknown58 && held->unknownb0 && (held->unknownac | 2) == 3) {
            CommandQueue05938c40 *queue = D_5938c40->queue;
            ReadLock01331c10 *readers = &queue->readers;
            FUN_01331c10(readers);
            if (Listener00b78ae0 *listener = held->listener) {
                Pass00ce9460 pass;
                pass.magnitude = queue->unknown39c;
                pass.unknown4 = 0;
                pass.small = pass.magnitude < 1e-5f;
                pass.unknownc = listener->unknown30;
                listener->slot8(&pass);
            }
            __sync_fetch_and_sub(&readers->count, 1);
            told = held;
        }
    }
    if (told) {
        D_5938c40->world->lockRead();
        FUN_00c59ef0(reinterpret_cast<Node00c59ef0 *>(other));
        D_5938c40->world->unlockRead();
    }
    FUN_00b78360(this);
    node->slot7();
    return 1;
}
