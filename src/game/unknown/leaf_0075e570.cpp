/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted00760920.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_581b510; /* derived name: GameObjectExt's type */

/* derived name: the name of the GameObjectExt records looked for
 * (func_007606f0.cpp) */
extern Name D_5817368;

/* derived name: the owner of a component (leaf_00d500c0.cpp) */
Object016b85e0 *FUN_00d500c0(Object01343880 *component); /* derived name */

/* derived names: for each object of kind 1 whose owner (FUN_00d500c0) has
 * a GameObjectExt that is not marked (bit 0 of its flags), has its int at
 * +0x30 set and is of the "Type" D_5817368: when that record's "SubType"
 * is one of the names, a reference to the object is appended to `out`
 * (FUN_00760920, its body in sight: the release after it reads the count
 * through the raise's address, `lea rbx, [rax+8]` at 0x75e735). The
 * owner's components are searched one at a time under its reader lock
 * (tlg_game_object016b85e0.h's nextComponent: the first drop folded,
 * `lock dec dword ptr [r12+0x30]` at 0x75e642, the later ones through r15) */
void FUN_0075e570(Array00760920 *out, const Array05943280<Counted00760920 *> *objects,
                  Array05943280<Name> *names)
{
    for (unsigned i = 0; i < objects->size(); ++i) {
        Counted00760920 *object = objects->at(i);
        if (object->kind34 != 1)
            continue;
        Object016b85e0 *owner = FUN_00d500c0(object);
        if (!owner)
            continue;
        unsigned next = 0;
        GameObjectExt *record;
        for (record = static_cast<GameObjectExt *>(owner->nextComponent(D_581b510, next)); record;
             record = static_cast<GameObjectExt *>(owner->nextComponent(D_581b510, next))) {
            if (!(record->flags5c & 1) && record->unknown30 && record->name == D_5817368)
                break;
        }
        if (!record)
            continue;
        for (unsigned j = 0; j < names->size(); ++j) {
            if ((*names)[j] == record->name58) {
                out->push(Ref00503fb0<Counted00760920>(object));
                break;
            }
        }
    }
}
