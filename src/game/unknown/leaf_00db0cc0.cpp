/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"
#include "tlg_game_scriptcode.h"

/* derived names: Lua's luaK_nil: n registers from `from` set to nil, by the
 * instruction before when it is a LOADNIL (opcode 26) the range joins and no
 * jump lands here (its B widened, the width of B by the opcode's mode), else
 * by a new LOADNIL */
void FUN_00db0cc0(CodeGen016bb0c0 *self, u32 from, int n) /* derived name */
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    int pc = fs->code.count;
    if (pc != 0 && pc > fs->lastTarget) {
        u32 &previous = fs->code.at(pc - 1);
        if ((previous & 0xfe000000) == 0x34000000) {
            u32 previousFrom = previous & 0xff;
            u32 previousTo = (previous >> 17) & 0xff;
            if (previousFrom <= from && from <= previousTo + 1) {
                u32 to = from + n - 1;
                if (to > previousTo) {
                    switch (D_598aa20[previous >> 25].mode) {
                    case 2:
                    case 4:
                        previous = (previous & 0xfc01ffff) | ((to << 17) & 0x3fe0000);
                        break;
                    default:
                        previous = (previous & 0xfe01ffff) | ((to << 17) & 0x1fe0000);
                        break;
                    }
                }
                return;
            }
        }
    }
    code(self, SCRIPT_ABC(26, from, from + n - 1, 0));
}
