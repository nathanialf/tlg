/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: FUN_001af9d0's sibling over the same table: returns the
 * first 16-byte entry of the array at +0x58 (as many as the byte at +0x28
 * counts) whose name equals `name` and whose byte at +0x2 is `kind`, or
 * null (also for a null name). An entry's name is stored as an offset from
 * its own field at +0xc. The entries' other fields are not traced. */
struct Entry001af930 /* derived name */
{
    u8 unknown0[2];
    u8 kind; /* +0x2 */
    u8 unknown3[9];
    u32 nameOffset; /* +0xc: from this field to the name */

    const char *name() const
    {
        return reinterpret_cast<const char *>(&nameOffset) + nameOffset;
    }
};

struct Object001af930 /* derived name */
{
    u8 unknown0[0x28];
    u8 count; /* +0x28 */
    u8 unknown29[0x2f];
    Entry001af930 *entries; /* +0x58 */
};

// NONMATCHING: FUN_001af930 (FUN_001af9d0's class, LoopStrengthReduce's choice): the base keeps the entry base
// in a stack slot and rebuilds the entry from the index at the exit (`shl r12, 4; add rax, r12`); this build walks
// the name field's pointer and returns it less 0xc (4 bytes short, one register fewer)
Entry001af930 *FUN_001af930(const Object001af930 *self, const char *name,
                            u8 kind) /* derived name */
{
    if (!name)
        return 0;
    for (int i = 0; i < self->count; i++)
        if (strcmp(self->entries[i].name(), name) == 0 && self->entries[i].kind == kind)
            return &self->entries[i];
    return 0;
}
