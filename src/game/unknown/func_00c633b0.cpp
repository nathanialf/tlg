/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"

/* derived names: the link of a pair of names and an object, under the
 * dispatcher's lock. The key is FUN_00c644d0's: the two indexes (the second
 * in the high half) when the first name is not empty, else the second's with
 * bit 63 set; two empty names link nothing. An object that holds the pair
 * already counts it once more; else a new link of the pair is appended to
 * the object's links, the reference to the receivers of the key's route (a
 * new route when the key has none) and, once, to the dispatcher's linked
 * references. The names are copied under the lock and released before it is
 * given back (0xc6342c to 0xc63455, 0xc638e8 to 0xc63953). */
// NONMATCHING: 1490 bytes for 1465 in a mini with leaf_0139e0d0.cpp (currentHeapIndex; round 2156B, 2
// compiles): every block and call is the base's, the registers are not. The base merges the address of the
// key's receivers itself over the two ways it is had (`lea rax, [r15 + 0x10]; mov [rbp - 0x58], rax` at
// 0xc634ae for a route found and at 0xc635a3 for a new one), the count and the capacity being read through the
// route: the table's lookup and its insertion return the receivers, not the route (InstCombine takes the
// field addresses back to a merged route and leaves the block's own). Not compiled: findRoute and addRoute
// giving `&route->receivers` or null
int FUN_00c633b0(Dispatcher00c644d0 *links, const Name &first, const Name &second,
                 const AtomicRef0045c470<Object016bdb18> &reference) /* derived name */
{
    if (!reference.get())
        return 0;
    u64 key = 0;
    if (first.index)
        key = u64(second.index) << 32 | first.index;
    else if (second.index)
        key = u64(second.index) | 0x8000000000000000ull;
    if (!key)
        return 0;

    MutexLock013847e0 lock(links->mutex);
    Link00c63970 link = {first, second, 1};
    Object016bdb18 *linked = reference.get();
    for (unsigned i = 0; i < linked->links.size(); ++i) {
        Link00c63970 &existing = linked->links.at(i);
        if (existing.first == link.first && existing.second == link.second) {
            ++existing.count;
            return 1;
        }
    }
    Route00c644d0 *route = links->findRoute(key);
    if (!route) {
        route = links->addRoute(key);
        if (!route)
            return 0;
    }
    reference.get()->links.pushOwned(link);
    route->receivers.pushOwned(reference);
    if (links->linked.contains(reference))
        return 1;
    links->linked.push(reference);
    return 1;
}

/* derived names: one link of the pair taken out of the object the reference
 * holds, under the dispatcher's lock: the object's count of links read
 * before the lock and the search bounded by it (`mov r12d, [rax+0x30]` at
 * 0xc639c1, `cmp r15d, r12d; jb`); the pair's count lowered at each link of
 * the pair, and when it reaches zero the reference leaves the receivers of
 * the key's route, the route (once empty) goes back to the free routes and
 * the reference leaves the dispatcher's linked references, then the link
 * itself is replaced by the object's last (0xc63a40 to 0xc63d7a). */
// NONMATCHING: draft (round 1351B): the base calls FUN_00c64690 for both removals, a void
// unordered removal (Array0081aaf0's removeUnordered, not yet a member of the growable array);
// written as the array's removeSwap
void FUN_00c63970(Dispatcher00c644d0 *links, const Name &first, const Name &second,
                  AtomicRef0045c470<Object016bdb18> &reference) /* derived name */
{
    if (!reference.get())
        return;
    u64 key = 0;
    if (first.index)
        key = u64(second.index) << 32 | first.index;
    else if (second.index)
        key = u64(second.index) | 0x8000000000000000ull;
    if (!key)
        return;
    const unsigned count = reference.get()->links.size();
    if (count == 0)
        return;

    MutexLock013847e0 lock(links->mutex);
    Name a = first;
    Name b = second;
    for (unsigned i = 0; i < count; ++i) {
        Link00c63970 &link = reference.get()->links.at(i);
        if (link.first == a && link.second == b) {
            --link.count;
            if (reference.get()->links.at(i).count == 0) {
                if (Route00c644d0 *route = links->findRoute(key)) {
                    int index = route->receivers.indexOf(reference);
                    if (index >= 0) {
                        route->receivers.removeSwap(index);
                        if (route->receivers.size() == 0) {
                            links->removeRoute(key);
                            index = links->linked.indexOf(reference);
                            if (index >= 0)
                                links->linked.removeSwap(index);
                        }
                    }
                }
                reference.get()->links.removeSwap(i);
                break;
            }
        }
    }
}
