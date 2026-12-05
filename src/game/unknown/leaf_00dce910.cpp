/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_load.h"

/* derived names: a reader of one byte at a time over a buffered source, the
 * callback FUN_00dccb8d's caller passes (lea at 0xdccb8d) to FUN_00dcdf60
 * beside the chunk name "HksReload" (the script VM's reload of a function):
 * sets the size it hands back to 1; when the buffer is used up, asks the
 * source's callback at +0x8 (with the state at +0x0, the source's argument at
 * +0x18 and the buffer's size at +0x38 to fill) for the next buffer, kept at
 * +0x30 with the position at +0x40 restarted, and reports "Error reading from
 * buffer" through FUN_00d9cfb0 (variadic, the state first) when there is
 * none; returns the byte's address and advances the position. Its first
 * argument (the state, passed by the caller) is not read. */
// NONMATCHING: GVN's scalar PRE makes the buffer field's address a phi of two GEPs (r14 kept
// across the call, a push more) where the base reloads [rbx+0x30] after the merge
const char *FUN_00dce910(lua_State *, Source00dce910 *source, size_t *size) /* derived name */
{
    *size = 1;
    if (source->position == source->size)
        refill(source);
    return source->buffer + source->position++;
}
