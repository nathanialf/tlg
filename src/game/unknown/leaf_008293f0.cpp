/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aeb28.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_type.h"

struct Member05938c40_38; /* derived name */

struct Object05938c40 { /* derived name */
    u8 unknown0[0x38];
    Member05938c40_38 *unknown38; /* +0x38: the loader FUN_00d44120 takes */
    u8 unknown40[0xc8];
    Object016b85e0 *world108; /* +0x108: the root the loaded node goes under */
};

extern Object05938c40 *D_5938c40;

extern const Type00503fb0 *D_581b938; /* derived name: the type of the child held */

/* derived name: the object an entry names found or made (not traced;
 * leaf_00caaf40.cpp); a node here */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);

int Object016aeb28::FUN_008293f0(const char *name)
{
    Object016b9108 *object = 0;
    const int loaded = FUN_00d44120(D_5938c40->unknown38, &object, Name(Name::intern(name)), 0);
    Object016b85e0 *found = 0;
    if (loaded) {
        Object016b85e0 *node = static_cast<Object016b85e0 *>(object);
        FUN_00c55dd0(node, D_5938c40->world108, 0);
        for (unsigned i = 0; i < node->children.size(); ++i) {
            found = node->childAt(i);
            if (::isKindOf(found->type, D_581b938)) {
                heldb8.set(found);
                break;
            }
            found = 0;
        }
    }
    return found != 0;
}
