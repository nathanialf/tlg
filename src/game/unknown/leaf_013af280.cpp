/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_element013af390.h"
#include "tlg_types.h"

/* derived names: slot 4 of the vtable at 0x16d1c38 (its pointer at
 * 0x16d1c68): the array it is given made a copy of the other it is
 * given (tlg_game_element013af390.h). The object is not read. */
struct Object013af280; /* derived name */

/* assignOwned gives the base's owner lookup with its null arm (0x13af2cc) and the element's own copy
 * constructor the word-by-word loop */
void FUN_013af280(Object013af280 *, Array05943280<Element013af390> *array,
                  const Array05943280<Element013af390> *other) /* derived name */
{
    array->assignOwned(*other);
}
