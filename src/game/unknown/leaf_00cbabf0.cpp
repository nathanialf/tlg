/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_string01331840.h"

/* derived names: the object the pointer at 0x5938c40 holds
 * (tlg_game_object01388080.h), as far as this function reads it: an int at
 * +0x15c and a name at +0x160 */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x15c];
    int unknown15c;  /* +0x15c */
    Name unknown160; /* +0x160 */
};

extern Object05938c40 *D_5938c40;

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
// NONMATCHING: 95/96, 4 compiles: all equal but the result's address returned (`mov rax, r14` before the epilogue, which the base does not have: not a returned Name by its bytes). Taken as storage (`void (Name *, ...)` or a constructor, both measured) the name's address is spilled and the stack guard's address kept in r14 instead (frame 0x2028): the base keeps the name's address in r14 and loads the guard's address twice.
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
