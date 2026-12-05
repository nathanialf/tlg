/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"

/* derived names: the record at +0x38 of the entry below: seven words (a
 * float first, flags at +0x18), three names, two ints after the second and
 * after the third; the same layout as leaf_00afcf70.cpp's Settings00afcf70,
 * which FUN_006147e0 passes on. A type of its own here: with one type for
 * both, its assignment has two callers in the module and stays out of line
 * (`call` at +0x108), where the base copies it in line in each */
struct Settings00616090 { /* derived name */
    float unknown0;       /* +0x0 */
    u32 unknown4[5];      /* +0x4 */
    u32 flags;            /* +0x18 */
    Name name1c;          /* +0x1c */
    Name name20;          /* +0x20 */
    int unknown24;        /* +0x24 */
    Name name28;          /* +0x28 */
    int unknown2c;        /* +0x2c */
    int unknown30;        /* +0x30 */
};

/* derived names: an entry FUN_006147e0 and FUN_007efe90 copy: a name, two
 * arrays of names, the settings record and two words */
struct Entry00616090 {                    /* derived name */
    void set(const Entry00616090 &other); /* derived name */

    Name name;                   /* +0x0 */
    Array05943280<Name> names8;  /* +0x8 */
    Array05943280<Name> names20; /* +0x20 */
    Settings00616090 settings;   /* +0x38 */
    int unknown6c;               /* +0x6c */
    int unknown70;               /* +0x70 */
};

/* FUN_00616090: the entry made a copy of another (the implicit assignment:
 * the name, each array as its operator= copies it, the settings' words and
 * names one by one) */
void Entry00616090::set(const Entry00616090 &other)
{
    *this = other;
}
