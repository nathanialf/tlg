/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013c8500.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

void *FUN_013bd790(void *heap, size_t size, int tag); /* derived name */

/* derived names: grows the stack's room by n values (as Lua's
 * luaD_growstack and luaD_reallocstack): a new block of twice the room
 * plus n and five spare values (tag 15); when the top and n fit the old
 * room after all the new block is given back, else the values are copied,
 * the rest cleared, every call record's base, every open upvalue's value,
 * the base and the top moved into it, and the old block (with its five
 * spare values) given back. The allocator is reached through
 * tlg_game_object013c8500.h's view of the same state. */
// NONMATCHING: 142/175 (635 bytes for 639): the base subtracts the old stack from the saved base and top
// before the upvalues' walk (`sub rsi, rbx; sub rdx, rbx`, the shifts after it) and forms both new pointers
// before the stores; here both are formed after the walk at their stores (s64 offsets taken before the
// walk move the subtractions but PRE the old stack's address into the call records' loop)
void FUN_00dbb2e0(HksCallInfo **callInfos, lua_State *state, int n)
{
    HksState00dd1740 *heap = reinterpret_cast<HksState00dd1740 *>(state);
    const int size = 2 * static_cast<int>(state->last - state->stack) + n + 5;
    const size_t bytes = size * sizeof(HksObject);
    HksObject *stack = static_cast<HksObject *>(FUN_013bd790(state, bytes, 15));
    if (state->top + n > state->last) {
        HksObject *top = state->top;
        HksObject *base = state->base;
        HksObject *old = state->stack;
        const u32 oldBytes =
            old ? (static_cast<int>(state->last - old) + 5) * sizeof(HksObject) : 0;
        memcpy(stack, old, oldBytes);
        memset(reinterpret_cast<char *>(stack) + oldBytes, 0, bytes - oldBytes);
        for (int i = state->callInfo - *callInfos; i >= 0; --i)
            (*callInfos)[i].base = stack + ((*callInfos)[i].base - old);
        for (HksUpvalue *upvalue = state->openUpvalues; upvalue; upvalue = upvalue->next)
            upvalue->value = stack + static_cast<int>(upvalue->value - old);
        state->last = stack + size - 5;
        state->stack = stack;
        state->base = stack + static_cast<int>(base - old);
        state->top = stack + static_cast<int>(top - old);
        externalFree(heap, old, oldBytes, 15);
    } else
        externalFree(heap, stack, bytes, 15);
}
