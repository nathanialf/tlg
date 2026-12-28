/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0134f620.h"
#include "tlg_game_registry00cb8240.h"

/* derived names: FUN_00cb8240 lists a table's objects (120 call sites):
 * under the table's lock, room is made in the array for every object of the
 * table, then each object whose name still names a record this thread may
 * use (tlg_game_node.h's isUsable) is appended. Returns the array's count,
 * read before the lock is given back (0xcb8454). */
int FUN_00cb8240(Type00503fb0 *self, Array05943280<Object016b9108 *> *objects)
{
    MutexLock013847e0 lock(self->lock);
    objects->reserve(objects->size() + self->objects.count);
    Type00503fb0::Iterator iterator(self);
    while (!iterator.done()) {
        Object016b9108 *object = iterator.next();
        const Object016b9108 *record =
            static_cast<const Object016b9108 *>(D_17ac870[object->name.index].record18);
        if (record && ((record->flags16 & 4) || threadMayUse()))
            objects->push(object);
    }
    return objects->size();
}

/* derived names: FUN_00cb8240 over counted references: under the lock of
 * the objects at 0x5945a38 (+0x201028) and then the table's, room is made
 * in the array for every object of the table, then each object whose name
 * still names a record this thread may use is appended by a reference
 * (FUN_0138e360). Returns the array's count, read before the objects' lock
 * is given back first, the table's after it (0xcb81c7 to 0xcb81f0) */
int FUN_00cb7f50(Type00503fb0 *self, Object0134f620 *objects)
{
    D_5945a38->lock201028.lock();
    MutexLock013847e0 lock(self->lock);
    objects->reserve(objects->size() + self->objects.count);
    Type00503fb0::Iterator iterator(self);
    while (!iterator.done()) {
        Object016b9108 *object = iterator.next();
        const Object016b9108 *record =
            static_cast<const Object016b9108 *>(D_17ac870[object->name.index].record18);
        if (record && ((record->flags16 & 4) || threadMayUse()))
            objects->add(Ref00503fb0<Object016b9108>(object));
    }
    const int count = objects->size();
    D_5945a38->lock201028.unlock();
    return count;
}

/* derived names: every object of a type's table whose name still names a
 * record this thread may use is handed to the visitor, with a reference held
 * over the call and what the caller gives beside it, under the type's lock,
 * until the visitor answers 0 (24 calls: the script's
 * "PropertySwitch_ReverseApply", leaf_001b5740.cpp, hands a Name;
 * FUN_00d38f30, the frame's materials, a time) */
void FUN_00cb8790(Type00503fb0 *self, Visit00cb8790 visit, void *context) /* derived name */
{
    MutexLock013847e0 lock(self->lock);
    Type00503fb0::Iterator iterator(self);
    while (!iterator.done()) {
        Object016b9108 *object = iterator.next();
        const Object016b9108 *record =
            static_cast<const Object016b9108 *>(D_17ac870[object->name.index].record18);
        if (record && ((record->flags16 & 4) || threadMayUse())) {
            if (!visit(Ref00503fb0<Object016b9108>(object).get(), context))
                break;
        }
    }
}
