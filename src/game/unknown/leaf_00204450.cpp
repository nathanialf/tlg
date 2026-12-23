/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"

/* derived names: the "DebugGeometry" objects in use, counted references
 * under the array's lock (made by FUN_001bd010, given up by FUN_001fb830) */
struct DebugGeometries057c9c60 : Array01343a80<AtomicRef0045c470<Object016a76f8>> {
    /* the reference appended unless the list has it */
    void addOnce(const AtomicRef0045c470<Object016a76f8> &geometry) /* derived name */
    {
        if (!contains(geometry))
            new (append()) AtomicRef0045c470<Object016a76f8>(geometry.get());
    }
};

extern DebugGeometries057c9c60 *D_57c9c60;

/* slot 7 */
void Object016a76f8::FUN_001af750()
{
    D_57c9c60->lock.lock();
    D_57c9c60->addOnce(AtomicRef0045c470<Object016a76f8>(this));
    D_57c9c60->lock.unlock();
}

/* slot 8 */
void Object016a76f8::slot8()
{
    D_57c9c60->lock.lock();
    const int index = D_57c9c60->indexOf(AtomicRef0045c470<Object016a76f8>(this));
    if (index >= 0)
        D_57c9c60->removeSwap(index);
    D_57c9c60->lock.unlock();
}
