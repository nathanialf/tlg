/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: an indexed expression as this function writes it (a view
 * of Expression016bb0c0's bytes from +0xc, to be named in the header): the
 * key as a register or constant at +0xc and, of a structure's slot (kind
 * 9), the structure at +0x10 and the key's constant at +0x18 */
struct IndexedExpression00da88a0 { /* derived name */
    u8 unknown0[0xc];
    int key;                          /* +0xc */
    HksStructurePrototype *structure; /* +0x10 */
    HksObject constant;               /* +0x18 */
};

/* derived name: the declared type of a structure's slot of a name: 0 when
 * the structure declares it (leaf_00db1200.cpp) */
int FUN_00db1200(Object016bb0c0 *self, HksStructurePrototype *structure, void *name,
                 TypeResult016bb0c0 &result);

/* derived names: an expression indexed by a key (Lua's luaK_indexed): the
 * key made a register or constant and the expression an indexed value
 * (kind 10); with structures enabled, a value declared a structure and
 * indexed by a constant key is a slot (kind 9) that keeps the structure
 * and the key's constant, and takes the declared type of the slot a string
 * key names; any other loses its declared type */
void FUN_00da88a0(Object016bb0c0 *self, Expression016bb0c0 *top,
                  Expression016bb0c0 *popped) /* derived name */
{
    IndexedExpression00da88a0 *indexed = reinterpret_cast<IndexedExpression00da88a0 *>(top);
    indexed->key = FUN_00daadc0(self, popped);
    top->kind = 10;
    if (!self->structures)
        return;
    if (top->type == 12) {
        switch (popped->kind) {
        case 4: {
            const HksObject constant = self->functions.top->constants.at(popped->info);
            top->kind = 9;
            indexed->constant = constant;
            indexed->structure = top->structure;
            if ((constant.type & 0xf) == 4) {
                TypeResult016bb0c0 result;
                if (!FUN_00db1200(self, top->structure, constant.value.pointer, result) &&
                    result.valid) {
                    top->type = result.type;
                    top->structure = result.structure;
                    return;
                }
            }
            break;
        }
        case 2:
        case 3:
        case 5: {
            top->kind = 9;
            HksObject constant;
            if (popped->kind == 2) {
                constant.type = 1;
                constant.value.boolean = 1;
            } else if (popped->kind == 3) {
                constant.type = 1;
                constant.value.boolean = 0;
            } else {
                constant.type = 3;
                constant.value.number = popped->number;
            }
            indexed->constant = constant;
            indexed->structure = top->structure;
            break;
        }
        }
    }
    top->type = -1;
}
