/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_object003319f0.h"
#include "tlg_game_object016a7ea8.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_57cb390;       /* derived name: the volume's type (leaf_002b0b70.cpp) */
extern const Type00503fb0 *D_57cb848; /* derived name: the type looked up (leaf_002c4210.cpp) */

/* derived name: whether one of the volumes the names name among the
 * object's children (the first child of the volume's type with that name,
 * as FUN_003f18f0 finds it) lists the name, the volume taking a target (its
 * name at +0x29c empty or its flag 0x20 set); 0 when the object's node has
 * nothing of the type at 0x57cb848 */
// NONMATCHING: 56/86, 313 bytes as the base (round 2206C), every instruction the base's but for its
// registers: the base keeps the object in r12 and the names in r15 (the names' copy first, 0x2c258e), the
// wanted index in esi and the children's block in rax
int FUN_002c2580(Object003319f0 *object, const Array05943280<Name> &names,
                 const Name &name) /* derived name */
{
    if (object && object->unknown28 && FUN_00c57870(object->unknown28, D_57cb848, 0)) {
        for (unsigned i = 0; i < names.size(); ++i) {
            const unsigned wanted = names.at(i).index;
            Holder003319f0 *children = object->holder;
            for (unsigned j = 0; j < children->children.size(); ++j) {
                Object016b85e0 *child = children->children.at(j);
                if (!child->isKindOf(D_57cb390))
                    continue;
                Object016a7ea8 *volume = static_cast<Object016a7ea8 *>(child);
                if (wanted == volume->name210.index) {
                    if (!volume->name29c.index || (volume->flags288 & 0x20)) {
                        for (unsigned k = 0; k < volume->names250.size(); ++k)
                            if (name == volume->names250.at(k))
                                return 1;
                    }
                    break;
                }
            }
        }
    }
    return 0;
}
