/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"
#include "tlg_game_scriptcode.h"
#include "tlg_types.h"

/* derived name: a size coded in a byte as a float of 3 bits of mantissa
 * and 5 of exponent, rounded up (Lua's luaO_int2fb) */
static inline u32 floatByte(u32 x)
{
    u32 e = 0;
    while (x >= 16) {
        x = (x + 1) >> 1;
        ++e;
    }
    if (x < 8)
        return x;
    return ((e + 1) << 3) | (x - 8);
}

/* derived names: slot 92 of the vtable at 0x16bb0c0, the end of a table
 * constructor (Lua's constructor after its closing brace): the items left
 * stored (lastlistfield: a call or a vararg last keeps all its values), the
 * table's instruction given its list and hash sizes (B by the width its
 * opcode's mode gives B), then the constructor popped */
void FUN_00daa080(Object016bb0c0 *self) /* derived name */
{
    Constructor016bb0c0 *cc = self->constructors.top;
    if (cc->toStore != 0) {
        if ((cc->item.kind & ~1) == 14) {
            FUN_00daa450(self, &cc->item);
            FUN_00da9f90(self, cc->table->info, cc->listItems, -1);
            --cc->listItems;
        } else {
            if (cc->item.kind != 0)
                toNextRegister(self, &cc->item);
            FUN_00da9f90(self, cc->table->info, cc->listItems, cc->toStore);
        }
    }
    u32 &code = self->functions.top->code.at(cc->pc);
    u32 i = code;
    u32 b = floatByte(cc->listItems);
    switch (D_598aa20[i >> 25].mode) {
    case 2:
    case 4:
        i = (i & 0xfc01ffff) | ((b << 17) & 0x3fe0000);
        break;
    default:
        i = (i & 0xfe01ffff) | ((b << 17) & 0x1fe0000);
        break;
    }
    code = i;
    u32 c = floatByte(cc->hashItems);
    code = (i & 0xffff00ff) | ((c & 0xff) << 8);
    self->constructors.pop();
}
