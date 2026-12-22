/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_registry00cb8240.h"
#include "tlg_game_visit00cb8490.h"

/* derived names: FUN_00cb8490 hands each object of a type's table that this
 * thread may use (tlg_game_node.h's isUsable, by the record its name names)
 * to a visitor, with the caller's argument. The table's lock is given back
 * around the visitor's call (0xcb85de, 0xcb85fe) with the object's count
 * raised by hand, as FUN_00c57120 raises its own (a reference object would
 * have its address taken by its release, and the last unlock and release are
 * tail calls: 0xcb86eb, 0xcb8760); a visitor that returns 0 ends the walk,
 * the lock not taken again (0xcb85f8 to 0xcb86f0). */
void FUN_00cb8490(Type00503fb0 *type, Visitor00cb8490 visit, void *argument) /* derived name */
{
    type->lock.lock();
    Type00503fb0::Iterator iterator(type);
    while (!iterator.done()) {
        Object016b9108 *object = iterator.next();
        const Object016b9108 *record =
            static_cast<const Object016b9108 *>(D_17ac870[object->name.index].record18);
        if (!record || !((record->flags16 & 4) || threadMayUse()))
            continue;
        if (object)
            addReference(object);
        type->lock.unlock();
        if (!visit(object, argument)) {
            if (object)
                dropReference(object);
            return;
        }
        type->lock.lock();
        if (object)
            dropReference(object);
    }
    type->lock.unlock();
}
