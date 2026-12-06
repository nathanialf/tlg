/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_object016aa8e0.h"

/* derived names: the list at +0xc8 of the game's record (the pointer at
 * 0x57c9390) as slot 8 sees it: a pointer list at +0xf8, its count at
 * +0x100 */

struct List057c9390_c8 { /* derived name */
    u8 unknown0[0xf8];
    Object016aa8e0 **entries; /* +0xf8 */
    unsigned count;           /* +0x100 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0xc8];
    List057c9390_c8 *unknownc8;
};

extern Object057c9390 *D_57c9390;

/* derived name: slot 8 (its pointer at 0x16aa930): the object taken out of
 * the game's list, the entries after it moved down one with memmove, then
 * the base's slot 8 (Object016aaa40's, 0x5016d0). The index stays -1 when
 * the object is not in the list (the move is made with it all the same). */
void Object016aa8e0::slot8()
{
    List057c9390_c8 *list = D_57c9390->unknownc8;
    unsigned index = -1;
    for (unsigned i = 0; i < list->count; ++i) {
        if (list->entries[i] == this) {
            index = i;
            break;
        }
    }
    Object016aa8e0 **entry = &list->entries[index];
    memmove(entry, entry + 1, (list->count - index - 1) * 8);
    --list->count;
    Object016aaa40::slot8();
}
