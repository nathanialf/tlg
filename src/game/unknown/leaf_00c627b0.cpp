/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_dispatcher00c644d0.h"

/* derived names: the dispatcher's routes one after another, bucket by
 * bucket: next() moves on to the route's next, or to the first of the
 * buckets after it, before it hands the route out (the shape of
 * NameTable::Iterator's, tlg_game_nametable.h). The first search ends in one
 * test of the route, reached with its first 0 when the buckets run out
 * (`xor r15d, r15d` at 0xc627eb, `test r15, r15` at 0xc62806), the second in
 * a constant 0 (`xor r15d, r15d` at 0xc62858) */
class RouteIterator00c627b0 /* derived name */
{
  public:
    explicit RouteIterator00c627b0(const Dispatcher00c644d0 *owner)
        : dispatcher(owner), bucket(0), route(0)
    {
        while (bucket < COUNT) {
            route = dispatcher->routes[bucket++];
            if (route)
                break;
        }
    }

    Route00c644d0 *next()
    {
        Route00c644d0 *current = route;
        if (current) {
            route = current->next;
            while (!route && bucket < COUNT)
                route = dispatcher->routes[bucket++];
        }
        return current;
    }

  private:
    enum { COUNT = sizeof(Dispatcher00c644d0::routes) / sizeof(Route00c644d0 *) };

    const Dispatcher00c644d0 *dispatcher;
    unsigned bucket;
    Route00c644d0 *route;
};

/* FUN_00c627b0: under the dispatcher's lock, every receiver of every route,
 * each route's from its last to its first, handed to FUN_01367fa0. One
 * caller (0xc36a80). derived name */
void FUN_00c627b0(Dispatcher00c644d0 *self)
{
    self->mutex.lock();
    RouteIterator00c627b0 routes(self);
    while (Route00c644d0 *route = routes.next()) {
        for (int i = route->receivers.size() - 1; i >= 0; --i)
            FUN_01367fa0(route->receivers.at(i).get());
    }
    self->mutex.unlock();
}
