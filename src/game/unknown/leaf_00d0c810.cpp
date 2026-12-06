/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_slots00d0c810.h"

/* FUN_00d0c810 */
void Slots00d0c810::set(const Name &name, unsigned index, u32 flags, int value)
{
    const u32 bit = 1u << index;
    if (flags & 1)
        mask118 |= bit;
    if (flags & 2)
        mask114 &= ~bit;
    setName(index, name);
    values[index] = value;
    count = count > index + 1 ? count : index + 1;
}

/* FUN_00d0c9f0: the bits of the slots a list of names separated by '|'
 * stands for, each name trimmed of spaces on both sides; a name no slot
 * holds adds nothing, and an empty or null list is 0 (FUN_006e1cc0 tests a
 * bit of it for the script's "bit_test") */
// NONMATCHING: 17/169, 555 bytes against 617: the base keeps the bits in a
// register merged at the loop's head (`mov [rbp-0x40], rax` at 0xd0ca40),
// compares the length first (`cmp r14, rax`) and is 62 bytes longer; the
// list is in rbx where this has r13.
u32 Slots00d0c810::bits(const char *list) const
{
    if (!list || !*list)
        return 0;
    u32 result = 0;
    const char *start = list;
    for (const char *bar = strchr(start, '|'); bar; bar = strchr(start, '|')) {
        while (isspace(*start))
            ++start;
        const char *next = bar + 1;
        const char *end = bar;
        while (end > start && isspace(end[-1]))
            --end;
        if (start != end)
            addBit(result, start, end - start);
        start = next;
    }
    while (isspace(*start))
        ++start;
    const char *end = start + strlen(start);
    while (end > start && isspace(end[-1]))
        --end;
    if (start != end)
        addBit(result, start, end - start);
    return result;
}
