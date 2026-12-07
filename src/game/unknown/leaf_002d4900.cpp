/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_name.h"
#include "tlg_game_tokenizer00cbf480.h"

/* derived names: the object FUN_002d4900 is handed (by FUN_002c6900 and
 * FUN_002ca480): a name at +0x20c */
struct Object002d4900 { /* derived name */
    u8 unknown0[0x20c];
    Name name20c; /* +0x20c */
};

/* derived names: whether any of the words of a name's string between bars
 * (each made a name, interned as a copy; an empty word names nothing) is in
 * the string of the object's name at +0x20c */
// NONMATCHING: the name's index is read from its reference here; the base has it by value in esi
// (`mov eax, esi`), the link's argument promotion of a static of its callers' unit (FUN_002c6900,
// FUN_002ca480, unwritten), as FUN_007f2e90 (leaf_007f2e90.cpp)
int FUN_002d4900(const Object002d4900 *object, const Name &words) /* derived name */
{
    const NameTableEntry017ac870 &entry = D_17ac870[words.index];
    Tokenizer00cbf480 reader(entry.string0, entry.length14);
    while (FUN_00cbf480(&reader, '|')) {
        const Name word(Name::intern(reader.word));
        if (strstr(object->name20c.string(), word.string()))
            return 1;
    }
    return 0;
}
