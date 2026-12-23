/* src/include/tlg_game_dispatcher00c644d0.h: the dispatcher of three-name
 * messages at +0xd0 of the record the pointer at 0x5938c40 holds (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_DISPATCHER00C644D0_H
#define TLG_GAME_DISPATCHER00C644D0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_handlers004acf60.h"
#include "tlg_game_mutex.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a7620.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_game_objectlist.h"

class Dispatcher00c644d0;                                                   /* derived name */
void FUN_00c644d0(Dispatcher00c644d0 *dispatcher, Object016a7620 *message); /* derived name */

/* derived names: the receivers of one key (+0x10 of its route, 24 bytes),
 * handed a message by FUN_00c63f30: the references FUN_00c633b0 links under
 * the key, an array with its lock word (the block, count and capacity
 * cleared in one 16-byte store, the owner's index at +0x10 and the zero at
 * +0x14: 0xc63560 to 0xc6358a; the append at 0xc63702) */
struct Receivers00c63f30 : Array01343a80<AtomicRef0045c470<Object016bdb18>> { /* derived name */
};

void FUN_00c63f30(Receivers00c63f30 *receivers, Object016a7620 *message); /* derived name */

/* derived names: one key's entry in the dispatcher's table: the key (a
 * name's index, a name's index with bit 63 set, or two names' indexes),
 * its receivers and the next entry of the bucket */
struct Route00c644d0 { /* derived name */

    /* a free route made ready by the table's allocation: only the
     * receivers made (0xc63550 to 0xc6358a) */
    Route00c644d0() {}

    /* a new route of a key: the key stored twice, then the receivers made
     * again (0xc635ab to 0xc635db) */
    explicit Route00c644d0(u64 key) : key(key), hash(key) {}

    u64 key;                     /* +0x0 */
    u64 hash;                    /* +0x8: the key again */
    Receivers00c63f30 receivers; /* +0x10 */
    Route00c644d0 *next;         /* +0x28 */
};

/* derived names: FUN_00c644d0 hands a message to the receivers its first
 * two names select. post() makes a message of three names, hands it on,
 * then destroys it when no receiver kept a reference to it (its count still
 * zero, or the released mark); the names are its arguments, copied by the
 * caller (the three `lock inc` before the message's operator new at
 * 0x9480a4) and released after the message is handed on. */
class Dispatcher00c644d0 /* derived name */
{
  public:
    /* in line in FUN_00c32940 (0xc33812 to 0xc3397f): empty, the pointer at
     * 0x59396d0 set to it, then its mutex made */
    Dispatcher00c644d0();

    void post(Name a, Name b, Name c) /* derived name */
    {
        send(a, b, c);
    }

    /* the message made of the three names, handed on and destroyed when
     * no receiver kept it */
    void send(const Name &a, const Name &b, const Name &c) /* derived name */
    {
        Object016a7620 *message = new Object016a7620(a, b, c);
        FUN_00c644d0(this, message);
        if (message->references == 0 || message->references == RELEASED)
            delete message;
    }

    /* a message the caller made handed on as a copy on the heap, the copy
     * destroyed when no receiver kept it: the copy's own vptr store is the
     * only one left even where the call sits in a loop (0xccacfe, the walk
     * of FUN_00ccabc0), the copy being made, handed on and dropped in a
     * body of its own before that body is inlined */
    template <class T> void sendCopy(const T &message) /* derived name */
    {
        T *copy = new T(message);
        FUN_00c644d0(this, copy);
        if (copy->references == 0 || copy->references == RELEASED)
            delete copy;
    }

    /* under the lock, the message handed to the receivers of the key's
     * route, the bucket the key's low byte */
    void deliver(u64 key, Object016a7620 *message) /* derived name */
    {
        mutex.lock();
        for (Route00c644d0 *route = routes[key & 0xff]; route; route = route->next) {
            if (route->key == key) {
                FUN_00c63f30(&route->receivers, message);
                break;
            }
        }
        mutex.unlock();
    }

    /* the route of a key, null for none (the bucket the key's low byte,
     * the keys compared: 0xc6348d to 0xc634ac) */
    Route00c644d0 *findRoute(u64 key) const /* derived name */
    {
        for (Route00c644d0 *route = routes[key & 0xff]; route; route = route->next)
            if (route->key == key)
                return route;
        return 0;
    }

    /* a new route of a key, made in a free route and put at the head of its
     * bucket, then counted (0xc635a3 to 0xc63601) */
    Route00c644d0 *addRoute(u64 key) /* derived name */
    {
        Route00c644d0 *route = allocateRoute();
        if (route) {
            new (route) Route00c644d0(key);
            route->next = routes[key & 0xff];
            routes[key & 0xff] = route;
            ++routeCount;
        }
        return route;
    }

    /* the route of a key taken out of its bucket (the bucket searched again
     * from its head with the route before it), its receivers destroyed and
     * the route put back at the head of the free routes, then uncounted
     * (0xc63b11 to 0xc63b76) */
    void removeRoute(u64 key) /* derived name */
    {
        Route00c644d0 *previous = 0;
        for (Route00c644d0 *route = routes[key & 0xff]; route; route = route->next) {
            if (route->key == key) {
                if (previous)
                    previous->next = route->next;
                else
                    routes[key & 0xff] = route->next;
                route->~Route00c644d0();
                route->next = freeRoutes;
                freeRoutes = route;
                --routeCount;
                return;
            }
            previous = route;
        }
    }

    /* the handler of a name replaced, the one it had returned (null for
     * none): a new name entered with a handler (FUN_004acf60), a null
     * handler taking the name's entry out (callers at 0x1f41f7, 0x225e15,
     * 0x481706) */
    Handler004acae0 setHandler(const Name &name, Handler004acae0 handler); /* derived name */

    Mutex013847e0 mutex;                          /* +0x0 */
    ObjectList00ce2900<Object016b9108> objects18; /* +0x18: its objects not traced */
    Route00c644d0 *routes[256];                   /* +0x50 */
    NameTableBlock *blocks;                       /* +0x850 */
    Route00c644d0 *freeRoutes;                    /* +0x858 */
    u32 routesPerBlock;                           /* +0x860 */
    u32 routeSize;                                /* +0x864 */
    u32 routeCount;                               /* +0x868 */
    u8 unknown86c[0x870 - 0x86c];
    /* the handlers by the hash of their name (FUN_00c63e20) */
    NameTable<HandlerEntry004acf60, 16> handlers; /* +0x870 */
    /* every reference linked under some key, each once (0xc637d3 to
     * 0xc638e5: searched, then appended) */
    Array01343a80<AtomicRef0045c470<Object016bdb18>> linked; /* +0x910; its lock +0x924 */

  private:
    /* a free route: when there is none a block of routesPerBlock routes of
     * routeSize bytes is allocated and its routes linked in turn (offsets
     * in 32 bits: `lea ecx, [r12+rcx]`), the block becoming the free list;
     * then the free list's head taken and made ready (0xc634cb to
     * 0xc6358a: the head stored at 0xc63545 and again at 0xc63559) */
    Route00c644d0 *allocateRoute() /* derived name */
    {
        if (!freeRoutes) {
            unsigned n = routesPerBlock;
            unsigned size = routeSize;
            NameTableBlock *block = (NameTableBlock *)malloc(n * size + sizeof(NameTableBlock));
            Route00c644d0 *first = (Route00c644d0 *)(block + 1);
            block->next = blocks;
            blocks = block;
            block->first = first;
            if (n) {
                u8 *bytes = (u8 *)first;
                for (unsigned i = 0; i < n - 1; ++i)
                    ((Route00c644d0 *)(bytes + i * size))->next =
                        (Route00c644d0 *)(bytes + (i + 1) * size);
                first[n - 1].next = 0;
            }
            freeRoutes = first;
        }
        Route00c644d0 *route = freeRoutes;
        freeRoutes = route->next;
        return new (route) Route00c644d0;
    }
};

#endif
