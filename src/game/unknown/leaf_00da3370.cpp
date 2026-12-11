/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: an empty function of a compiler (Lua's open_func's
 * FuncState): its script state, its name and its compiler kept, every stack
 * empty over the state, no pending jump (-1), no register used and two
 * kept, no last target (-1). The stacks take the state from the member:
 * the base reads it back twice (`mov rax, [rdi]` at 0xda3466 and 0xda3541),
 * where the optimiser's search for the store gave up. */
ScriptFunction016bb0c0::ScriptFunction016bb0c0(lua_State *s, Object016bb0c0 *self,
                                               HksString *functionName)
    : state(s), unknown8(0), unknown10(0), constants(state), scopes(state), code(state),
      lines(state), name(functionName), pendingJumps(-1), freeRegister(0), maxStack(2),
      protos(state), locals(state), activeIndexes(state), activeCount(0), upvalues(state),
      vararg(0), lineDefined(0), parameterCount(0), unknownf64(), lastTarget(-1),
      parameterTypes(state), targets(state), expressions(state), loops(state), owner(self),
      pending(state), slots(state)
{
}
