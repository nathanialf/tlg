/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"

/* derived names: a block of strings: their count, then the offsets from the
 * block of a table of 32-bit offsets and of the strings those offsets are
 * counted from (FUN_00be60f0: `mov ecx, [rax+4]; mov edx, [rax+8]; add rcx,
 * rax; add rdx, rax`) */
struct Strings00be60f0 { /* derived name */
    unsigned count;      /* +0x0 */
    unsigned offsets;    /* +0x4 */
    unsigned strings;    /* +0x8 */

    const char *string(unsigned index) const
    {
        const u8 *block = reinterpret_cast<const u8 *>(this);
        const unsigned *table = reinterpret_cast<const unsigned *>(block + offsets);
        return reinterpret_cast<const char *>(block + strings) + table[index];
    }
};

/* derived names: the object FUN_00be60e0 (slot 1 of the vtable at 0x16b7a90)
 * hands over: its block of strings at +0x28 and their names at +0x70. The
 * class is not traced. */
struct Object00be60f0 { /* derived name */
    u8 unknown0[0x28];
    const Strings00be60f0 *strings28; /* +0x28 */
    u8 unknown30[0x40];
    Array05943280<Name> names70; /* +0x70 */

    /* the string of an index, read through the block's pointer each time */
    const char *string(unsigned index) const /* derived name */
    {
        return strings28->string(index);
    }
};

/* the names made again from the block's strings, unless there are as many
 * names as strings already: the names emptied with room for every string,
 * then each string's name appended (a null or empty string names nothing) */
// NONMATCHING: 104/113 single-file, 408 bytes as the base: the two block offsets are added as
// `lea rcx, [rcx+rax]; lea rax, [rdx+rax]` (the index then in edx), where the base adds them in
// place, `add rcx, rax; add rdx, rax`, the index in eax (the two-address pass's choice)
void FUN_00be60f0(Object00be60f0 *object) /* derived name */
{
    const Strings00be60f0 *strings = object->strings28;
    if (object->names70.size() == strings->count)
        return;
    object->names70.clear(strings->count);
    for (unsigned i = 0; i < strings->count; ++i)
        object->names70.push(Name(Name::intern(object->string(i))));
}
