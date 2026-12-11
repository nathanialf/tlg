/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_string01331840.h"

/* derived name: where a text first holds another, -1 when it does not */
static inline int find(const String01331840 &text, const char *other)
{
    const char *found = strstr(text.text, other);
    return found ? found - text.text : -1;
}

/* derived name: a text cut to at most `length` characters */
static inline void truncate(String01331840 &text, unsigned length)
{
    text.length = (unsigned)text.length < length ? (unsigned)text.length : length;
    text.text[(unsigned)text.length] = 0;
}

/* derived name: the 32-bit FNV-1a hash of `length` characters, each signed */
static inline u32 hashOf(const char *text, u32 length)
{
    u32 hash = 0x811c9dc5;
    for (; length != 0; --length)
        hash = (hash ^ *text++) * 0x1000193;
    return hash;
}

/* derived names: a name made for an object and a number: the object's own
 * name up to its "_#", then "_#" and the eight hexadecimal digits of the
 * 32-bit FNV-1a hash of the number, the game's name at +0x160, its int at
 * +0x15c and the object's address written out. FUN_00cb8ac0 makes one on
 * its frame (0xcb8ae4) and reads it as a name. */
// NONMATCHING: 95/96 single-unit: all equal but the result's address returned (`mov rax, r14` before the epilogue, which
// the base does not have). Round 1713E (one diagnostic: the unit's linked IR with `sret` taken off the result and its
// `noalias` kept, through the code generator alone: every instruction the base's): the base's function is a Name
// returned by value whose `sret` the link replaced by `noalias` (ArgumentPromotion.cpp:248-261 of 3.7.1), which it
// does only for a function with local linkage whose every use is a direct call (:209, :232): a `static` function of
// the unit of its one caller, FUN_00cb8ac0 (0xcb8af5; 648 bytes, unwritten). Written `static` here alone it is
// discarded (no caller). `void (Name *, ...)` and a constructor (no `noalias`) spill the name's address (frame 0x2028).
Name FUN_00cbabf0(const Object016b9108 *object, int number) /* derived name */
{
    String01331840 text;
    FUN_01331840(&text, "%s", object->name.string());
    const int mark = find(text, "_#");
    if (mark >= 0)
        truncate(text, mark);
    String01331840 key;
    FUN_01331840(&key, "%d%s%d%p", number, D_5938c40->unknown160.string(), D_5938c40->unknown15c,
                 object);
    FUN_01346a00(&text, "_#%08x", hashOf(key.text, key.length));
    return Name(text);
}
