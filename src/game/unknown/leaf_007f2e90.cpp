/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_tokenizer00cbf480.h"

/* derived names: the words of a name's string between colons, each made a
 * name (interned as a copy; an empty word names nothing), put in the array,
 * which is emptied first (FUN_007ecec0 and FUN_007efe90 pass a local array;
 * the link passes the name's index by value) */
// NONMATCHING: equal but the name's index read from its reference (`mov eax, [rsi]`) where the base has it by value (`mov eax, esi`): the link's argument promotion of a static of its callers' unit (FUN_007ecec0, FUN_007efe90, unwritten)
void FUN_007f2e90(Array05943280<Name> &names, const Name &name) /* derived name */
{
    const NameTableEntry017ac870 &entry = D_17ac870[name.index];
    Tokenizer00cbf480 words(entry.string0, entry.length14);
    names.clear(0);
    while (FUN_00cbf480(&words, ':'))
        names.push(Name(Name::intern(words.word)));
}
