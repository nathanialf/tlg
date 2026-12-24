/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_property00e78f90.h"

/* derived name: the property of a name's index in a type's own table only
 * (no parent walked: FUN_00cb7e20's inner search), copied out when there is
 * somewhere to put it. Answers whether one was found. Called by 0x726360
 * and 0xcbcc60. */
int FUN_00cb7d00(const Type00503fb0 *type, unsigned key, Property00e78f90 *property)
{
    int found = 0;
    if (type->properties.chainCount == 0)
        return found;
    for (PropertyNode00cb7e20 *node = type->properties.chains[key % type->properties.chainCount];
         node; node = node->next) {
        if (node->key == key) {
            found = 1;
            if (property)
                *property = node->property;
            return found;
        }
    }
    return found;
}
