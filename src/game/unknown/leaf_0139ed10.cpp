/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d0298.h"

/* slot 2 (derived name): an item's word at +0x8. It is the class's key
 * function, so this file emits the vtable and with it the inline
 * destructors: the base-object one (D2, FUN_013a05f0), the complete one (D1,
 * FUN_0139ecd0, a jump to the D2) and the deleting one (D0, FUN_013a06e0). */
int Object016d0298::FUN_0139ece0(const Item016d0298 *item) const
{
    return item->unknown8;
}

void Object016d0298::FUN_0139ed10(Array05943280<Element016d0298> &array,
                                  const Array05943280<Element016d0298> &other) /* derived name */
{
    if (&array == &other)
        return;
    unsigned size = other.size();
    array.resize(size);
    if (size) {
        const Element016d0298 *values = other.begin();
        memcpy(&array[0], values, size * unsigned(sizeof(Element016d0298)));
    }
}

void Object016d0298::FUN_0139ee40(Array05943280<Element016d0298> &array,
                                  unsigned size) /* derived name */
{
    array.resize(size);
}
