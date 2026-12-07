/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0134f620.h"
#include "tlg_game_registry00cb8240.h"

/* derived names: FUN_00cb8240 lists a table's objects (120 call sites):
 * under the table's lock, room is made in the array for every object of the
 * table, then each object whose name still names a record this thread may
 * use (tlg_game_node.h's isUsable) is appended. Returns the array's count,
 * read before the lock is given back (0xcb8454). */
// NONMATCHING: an unrotated list loop, 585 bytes against 591: the base keeps the walk's test at
// its head (`test r12, r12; je` at 0xcb8327, which both exits of the first bucket scan and every
// path of the body reach), the build rotates it and threads the first scan past it; the array's
// address is kept in rdi and at [rbp-0x30] in the base, on the stack only in the build
int FUN_00cb8240(Registry00cb8240 *self, Array05943280<Object016b9108 *> *objects)
{
    ScopedLock05945a38 lock(&self->lock);
    objects->reserve(objects->size() + self->count);
    Registry00cb8240::Iterator iterator(self);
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
// NONMATCHING: module-only class (round 1471D, 2 compiles): in a mini with func_00cbb000.cpp, func_00c14bc0.cpp,
// leaf_0138e360.cpp and leaf_00c7aac0.cpp 745 bytes against 748, the walk FUN_00cb8240's: the base keeps the
// walk's test at its head and the bucket index 64 bits wide (`mov r15d, r15d`, `inc r15`), the build rotates the
// loop (the append with a null reference laid out after it) and counts in 32 bits; the table's lock address kept
// in r14 where the base spills it to [rbp-0x48]
int FUN_00cb7f50(Registry00cb8240 *self, Object0134f620 *objects)
{
    D_5945a38->lock201028.lock();
    ScopedLock05945a38 lock(&self->lock);
    objects->reserve(objects->size() + self->count);
    Registry00cb8240::Iterator iterator(self);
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
