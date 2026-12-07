/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016ae740.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the record of `kind` and `id` among the records of the
 * node's components of Object016ae740's class, the components taken one at
 * a time under the node's reader count (`lock dec dword ptr [r15 + 0x30]`
 * after the first search, `lock dec dword ptr [rax]` after the later ones);
 * kind 2 matches a record of any kind. Called by FUN_013eb1f0 and
 * FUN_013eb660 (slot 8 of several classes), FUN_00ffe8c0 and FUN_0126a510. */
// NONMATCHING: equal only with isKindOf inlined (a mini with func_00503fb0.cpp);
// there 574 bytes against 537, the structure equal (the first search peeled,
// the kind test unswitched): the found component kept in rax where the base
// has rcx, so the result's 0 is spilled to a second frame slot, and the two
// exits of each later search are two blocks where the base has one
Record016ae740 *FUN_009f0260(Object016b85e0 *node, int kind, int id)
{
    unsigned next = 0;
    for (Component00503fb0 *component = node->nextComponent(D_581b3d0, next); component;
         component = node->nextComponent(D_581b3d0, next)) {
        const Array01343a80<Ref00503fb0<Object016b9108>> &records =
            static_cast<Object016ae740 *>(static_cast<Object016b9108 *>(component))->records();
        for (unsigned i = 0; i < records.size(); ++i) {
            Record016ae740 *record = static_cast<Record016ae740 *>(records.at(i).get());
            if ((kind == 2 || record->kind == kind) && record->id == id)
                return record;
        }
    }
    return 0;
}
