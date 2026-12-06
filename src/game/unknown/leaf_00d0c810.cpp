/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_name.h"

/* derived names: up to 32 slots of a name and an int, in two arrays (+0x14,
 * +0x94), the number in use at +0x10 and two masks of the slots (+0x114,
 * +0x118). FUN_00d0c810 sets a slot; it is called from many of the game's
 * units (FUN_0101b840, FUN_0102d160 and on). Neither the slots' meaning nor
 * the owner is traced. */
class Slots00d0c810 /* derived name */
{
  public:
    void set(const Name &name, unsigned index, u32 flags, int value);
    u32 bits(const char *list) const;

  private:
    /* the bit of the slot whose name is the text of the length given set
     * in bits, nothing for none: the slots in use walked, an empty one
     * skipped, the length compared before the characters (strlen's result
     * taken as 32 bits: `and rax, rcx` with 0xffffffff at 0xd0caea) */
    void addBit(u32 &bits, const char *start, size_t length) const /* derived name */
    {
        for (unsigned i = 0; i < count; ++i) {
            if (names[i].index == 0)
                continue;
            const char *string = names[i].string();
            const unsigned size = strlen(string);
            if (size == length && strncmp(start, string, length) == 0) {
                bits |= 1u << i;
                return;
            }
        }
    }

    void setName(unsigned index, Name name)
    {
        names[index] = name;
    }

    u8 unknown0[0x10];
    unsigned count; /* +0x10 */
    Name names[32]; /* +0x14 */
    int values[32]; /* +0x94 */
    u32 mask114;    /* +0x114: bit 1 of the flags clears the slot's bit */
    u32 mask118;    /* +0x118: bit 0 of the flags sets it */
};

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
