/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_dispatcher00c644d0.h"

void FUN_01367fa0(Object016bdb18 *target); /* derived name */

/* derived names: the dispatcher's routes one after another, bucket by
 * bucket: next() moves on to the route's next, or to the first of the
 * buckets after it, before it hands the route out (the shape of
 * Registry00cb8240's, tlg_game_registry00cb8240.h) */
class RouteIterator00c627b0 /* derived name */
{
  public:
    explicit RouteIterator00c627b0(const Dispatcher00c644d0 *owner)
        : dispatcher(owner), route(0), bucket(0)
    {
        nextBucket();
    }

    bool done() const
    {
        return route == 0;
    }

    Route00c644d0 *next()
    {
        Route00c644d0 *current = route;
        route = current->next;
        if (!route)
            nextBucket();
        return current;
    }

  private:
    void nextBucket()
    {
        while (bucket < 256) {
            route = dispatcher->routes[bucket++];
            if (route)
                break;
        }
    }

    const Dispatcher00c644d0 *dispatcher;
    Route00c644d0 *route;
    unsigned bucket;
};

/* FUN_00c627b0: under the dispatcher's lock, every receiver of every route,
 * each route's from its last to its first, handed to FUN_01367fa0. One
 * caller (0xc36a80). derived name */
// NONMATCHING: 275 bytes for 273, 13/86 single-unit (round 911E, 2 compiles): the lock, the second search
// of the buckets (in next()), the receivers' loop and the unlock are the base's shape. Residual, the class
// of FUN_00cb8240 and FUN_008edad0 (the first search of the buckets): the base walks the buckets with a
// pointer, the route's register zeroed before the loop, and both ways out of the search reach one test
// (`test r15, r15; je` at 0xc62806); this build indexes the table and threads the search's running out
// past the test, so the dispatcher stays in a register (r15) and every register after differs. The
// search as `while (!route && bucket < 256)` under `while (route = next())` gives the same first search
// and a worse second (274 bytes). Lead (read, not compiled): in the base the value the header's phi
// takes round the search is not the value the null test reads (GVN's edge propagation and
// JumpThreading both fold it here), while the second search's is (`xor r15d, r15d` at 0xc62858).
void FUN_00c627b0(Dispatcher00c644d0 *self)
{
    self->mutex.lock();
    RouteIterator00c627b0 routes(self);
    while (!routes.done()) {
        Route00c644d0 *route = routes.next();
        for (int i = route->receivers.size() - 1; i >= 0; --i)
            FUN_01367fa0(route->receivers.at(i).get());
    }
    self->mutex.unlock();
}
