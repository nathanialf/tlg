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
 * the string of the object's name at +0x20c. The words come as the name's
 * index: the callers test it and hand it over (0x2c7410, 0x2cc361) */
int FUN_002d4900(const Object002d4900 *object, unsigned words) /* derived name */
{
    const NameTableEntry017ac870 &entry = D_17ac870[words];
    Tokenizer00cbf480 reader(entry.string0, entry.length14);
    while (FUN_00cbf480(&reader, '|')) {
        const Name word(Name::intern(reader.word));
        if (strstr(object->name20c.string(), word.string()))
            return 1;
    }
    return 0;
}
