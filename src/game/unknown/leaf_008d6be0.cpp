/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_string.h"

/* derived name: an argument's string, null past the frame's top */
static inline const char *stringArgument(lua_State *state, int argument)
{
    HksObject *value = state->base + (argument - 1);
    return value < state->top ? FUN_00db6b20(state, value, 0) : 0;
}

/* derived names: the script C function FUN_001db8b0 registers (lea at
 * 0x1de094) under the script name "MC_GetSplit": the first argument's
 * string split at the characters of the second (strtok over a copy of
 * 1024 bytes, 62 parts at most), each part's spaces trimmed from both
 * ends, the parts pushed as an array (a table from 1); one result. The C
 * function's own name is unknown. */
// NONMATCHING: register assignment and a spill (533 against 517 bytes): the base holds the state in r15 and saves it at [rbp-0x638] across the strtok loop, the build in rbx with no slot.
int FUN_008d6be0(lua_State *state) /* derived name */
{
    const char *text = stringArgument(state, 1);
    const char *separators = stringArgument(state, 2);
    char buffer[1024];
    char *parts[64];
    strcpy(buffer, text);
    char *next = buffer;
    int count = 0;
    for (;;) {
        char *part = strtok(next, separators);
        parts[count] = part;
        if (!part)
            break;
        int end = strlen(part);
        while (end > 0 && part[end - 1] == ' ')
            --end;
        part[end] = 0;
        int start = 0;
        while (part[start] == ' ')
            ++start;
        if (start != 0) {
            const size_t length = strlen(part + start);
            memmove(part, part + start, length);
            part[length] = 0;
        }
        ++count;
        next = 0;
        if (count >= 62)
            break;
    }
    FUN_00d91880(state, count, 0);
    for (int i = 0; i < count; ++i) {
        pushInteger(state, i + 1);
        pushString(state, parts[i]);
        setTable(state);
    }
    return 1;
}
