/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"
#include "tlg_hks_string.h"

/* derived names: the strings the script compiler has fixed, seen from the
 * VM's table of strings (the pointer at +0x10 of the table, +0x1b8 of the
 * global): a stack of them in chunks of 32 (each 0x108 bytes, the one
 * before linked at +0x100), the first chunk inside it at +0x18, the next
 * free slot at +0x10 and the chunk in use at +0x120; a new chunk comes from
 * the heap at +0x0 (FUN_013bd790, tag 0x1f) */
struct FixedChunk00dd0a60 {
    HksString *strings[32];
    FixedChunk00dd0a60 *previous; /* +0x100 */
};

struct FixedStrings00dd0a60 {
    lua_State *heap; /* +0x0 */
    u8 unknown8[0x8];
    HksString **top;            /* +0x10 */
    FixedChunk00dd0a60 chunk18; /* +0x18 */
    FixedChunk00dd0a60 *chunk;  /* +0x120 */

    /* derived name: a string fixed once: bit 62 of its length word set and
     * the string pushed, a new chunk linked when the one in use is full */
    void fix(HksString *string)
    {
        if (string->lengthAndFlags & 0x4000000000000000)
            return;
        *top = string;
        string->lengthAndFlags |= 0x4000000000000000;
        if (top == &chunk->strings[31]) {
            FixedChunk00dd0a60 *added = static_cast<FixedChunk00dd0a60 *>(
                FUN_013bd790(heap, sizeof(FixedChunk00dd0a60), 0x1f));
            added->previous = chunk;
            top = added->strings;
            chunk = added;
        } else {
            ++top;
        }
    }
};

struct StringTable00dd0a60 {
    HksGlobal::HksStringTable strings;
    FixedStrings00dd0a60 *fixed; /* +0x10 */
};

/* derived name: the string of a text for the script compiler (Lua's
 * luaX_newstring): the VM's string of it (FUN_00dd06f0 with hashString's
 * hash), fixed the first time (bit 62 of its length word set, unless that
 * or bit 63 is set already) and pushed on the fixed strings */
HksString *FUN_00dd0a60(HksGlobal::HksStringTable *strings, lua_State *state, const char *name,
                        size_t length)
{
    HksString *string = FUN_00dd06f0(strings, state, 0, name, length, hashString(name, length));
    if (static_cast<s64>(string->lengthAndFlags) >= 0)
        reinterpret_cast<StringTable00dd0a60 *>(strings)->fixed->fix(string);
    return string;
}
