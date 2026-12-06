/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_cache0138e140.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"

/* derived names: what slot 5 is given: a heap at +0x18 and a cache at
 * +0x30 (FUN_00bea1f0; not traced further) */
struct Context00bea1f0 { /* derived name */
    u8 unknown0[0x18];
    Owner05943280 *heap; /* +0x18 */
    u8 unknown20[0x10];
    Cache0138e140 *cache; /* +0x30 */
};

class Object016b7b58;

/* derived names: what slot 5 calls before and after its children's */
void FUN_00c1b410(Context00bea1f0 *context, Object016b7b58 *object, int value);
void FUN_00c1b520(Context00bea1f0 *context, Object016b7b58 *object, int value);

/* derived names: the class whose vtable is at 0x16b7b58
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00be8ca0
 * and its destructor FUN_00be9e30), derived from Object016b9108: its slots
 * 2 to 4 are the base's, slot 5 FUN_00bea1f0 and slot 6 FUN_00c1b350. Its
 * fields are traced where the destructor tears them down: a reference
 * another thread may replace at +0x28, four arrays of counted references
 * from +0x30 (each torn down by 0x134f620) and two references at +0x98 and
 * +0xa0. */
class Object016b7b58 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016b7b58();
    virtual void slot5(Context00bea1f0 *context); /* derived name; FUN_00bea1f0 */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */

  private:
    u8 unknown24[0x4];
    AtomicRef0045c470<Object016b9108> shared28; /* +0x28 */
    Object0134f620 array30;                     /* +0x30 */
    Object0134f620 array48;                     /* +0x48 */
    Object0134f620 array60;                     /* +0x60 */
    Object0134f620 array78;                     /* +0x78 */
    u8 unknown90[0x8];
    Ref00503fb0<Object016b9108> held98; /* +0x98 */
    Ref00503fb0<Object016b9108> heldA0; /* +0xa0 */
};

/* derived name: the complete destructor FUN_00be9e30: the array at +0x48
 * has its references released (its block kept) and the shared reference
 * is emptied by compare-and-swap, then the members and the base are torn
 * down. FUN_00bea1d0, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016b7b58::~Object016b7b58()
{
    array48.removeAll();
    shared28.clear();
}

/* derived names: slot 5: with the shared object at +0x28 set, the cache's
 * object of this one's name (made when there is none) marked 1 when it was
 * 0 (the shared object's own then marked 0), slot 5 run over the array at
 * +0x30 and the shared object, and the mark set to the shared object's
 * mark again (1 without one); FUN_00c1b410 before and FUN_00c1b520 after */
void Object016b7b58::slot5(Context00bea1f0 *context)
{
    Cache0138e140 *cache = context->cache;
    Item0138e140 *item = 0;
    if (cache) {
        if (!shared28.get())
            return;
        item = cache->get(context->heap, name);
    }
    if (!shared28.get())
        return;
    if (item->state24 != 1) {
        if (item->state24 != 0)
            return;
        item->state24 = 1;
        if (Item0138e140 *other = cache->find(shared28.get()->name.index))
            other->state24 = 0;
    }
    FUN_00c1b410(context, this, 0);
    for (unsigned i = 0; i < array30.size(); ++i)
        static_cast<Object016b7b58 *>(array30.at(i).get())->slot5(context);
    int state = 1;
    if (Object016b9108 *shared = shared28.get()) {
        static_cast<Object016b7b58 *>(shared)->slot5(context);
        if (shared28.get())
            if (Item0138e140 *other = cache->find(shared28.get()->name.index))
                state = other->state24;
    }
    item->state24 = state;
    FUN_00c1b520(context, this, 0);
}
