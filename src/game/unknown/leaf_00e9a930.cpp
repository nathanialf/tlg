/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_registry00cb8240.h"
#include "tlg_game_type.h"

/* the resource class of leaf_00cf6380.cpp and the undo of its set-up */
class Object016b9b20;
void FUN_00cf65a0(Object016b9b20 *resource);

/* derived name: undoes the set-up of every object of the type named "PhysicsMeshBuffer" (the
 * name's string from 0x15c18d3): the type found by its name, a list made of its objects
 * (FUN_00cb8240; the type's record is the table that one reads), FUN_00cf65a0 on each; the
 * list's count read from the list (0xe9aa10) */
void FUN_00e9a930() /* derived name */
{
    Type00503fb0 *type = D_5945a38->type(Name("PhysicsMeshBuffer", false));
    if (type) {
        Array01343a80<Object016b9108 *> objects;
        FUN_00cb8240(reinterpret_cast<Registry00cb8240 *>(type), &objects);
        const unsigned count = objects.size();
        for (unsigned i = 0; i < count; ++i)
            FUN_00cf65a0(reinterpret_cast<Object016b9b20 *>(objects.at(i)));
    }
}
