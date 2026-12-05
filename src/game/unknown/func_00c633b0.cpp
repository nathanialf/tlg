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
// NONMATCHING: draft; the appends to the object's links and to the route's receivers grow
// through the owner the block's header names with a null default (`cmp edx, 0xa; jne` at
// 0xc6366f and 0xc6375e, reallocateOwnedBlock's form), the linked references' through the
// header's owner (0xc6387b); the draft grows all three the second way
int FUN_00c633b0(Dispatcher00c644d0 *links, const Name &first, const Name &second,
                 AtomicRef0045c470<Object016b9108> &reference) /* derived name */
{
    if (!reference.get())
        return 0;
    u64 key;
    if (first.index)
        key = u64(second.index) << 32 | first.index;
    else if (second.index)
        key = u64(second.index) | 0x8000000000000000ull;
    else
        return 0;

    MutexLock013847e0 lock(links->mutex);
    Link00c63970 link = {first, second, 1};
    Linked00c63970 *linked = static_cast<Linked00c63970 *>(reference.get());
    for (int i = 0; i < linked->links.size(); ++i) {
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
    static_cast<Linked00c63970 *>(reference.get())->links.push(link);
    route->receivers.push(reference);
    if (links->linked.contains(reference))
        return 1;
    links->linked.push(reference);
    return 1;
}
