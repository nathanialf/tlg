/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_002c0420: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
/* Round 582D (scratch d582): an exchange written as an inline function whose body is `lock cmpxchg` (eax out, or its own sete) gives no pushfq anywhere in the module: the flags copied are a compiler exchange's. */
/* NONMATCHING FUN_002c0550: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
#include "tlg_game_object002c0420.h"

/* the count, read under the array's lock */
int FUN_002c0420(Object002c0420 *self) /* derived name */
{
    self->elements.lock.lock();
    int count = self->elements.size();
    self->elements.lock.unlock();
    return count;
}

/* the element at `index`, read under the array's lock; null past the
 * count (`cmp [rsi+0x248], eax; jbe`, the index then sign-extended) */
Element002c0550 *FUN_002c0550(Object002c0420 *self, int index) /* derived name */
{
    self->elements.lock.lock();
    Element002c0550 *element =
        static_cast<unsigned>(index) < self->elements.size() ? self->elements.at(index) : 0;
    self->elements.lock.unlock();
    return element;
}
