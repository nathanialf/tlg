/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016b8300.h"
#include "tlg_game_string01331840.h"

/* derived names: an object of the two lists slot 8 names: its name at
 * +0x24 */
class Item00c24300 : public Object016b9108 /* derived name */
{
  public:
    Name name24; /* +0x24 */
};

/* derived names: what slot 8 of the vtable at 0x16b8300 is given: two lists
 * of objects at +0x38 and +0x50 and, at +0x68, the hash of their names
 * joined */
struct Lists00c24300 { /* derived name */
    u8 unknown0[0x38];
    Array01343a80<Item00c24300 *> first;  /* +0x38 */
    Array01343a80<Item00c24300 *> second; /* +0x50 */
    u32 hash;                             /* +0x68 */
};

/* derived name: slot 8 of the vtable at 0x16b8300 (its pointer at
 * 0x16b8350): the names of the objects of both lists joined one after
 * another into one name, whose 32-bit FNV-1a hash (each character signed)
 * is kept at +0x68 of the lists; the object itself is not read */
// NONMATCHING: every instruction the base's but the frame (4 compiles): the base gives each loop's
// text a slot of its own (0x2028 bytes, the first at -0x1038, the second at -0x2040, the lists at
// -0x2048), this build shares one (0x1028). Both texts at function scope give two slots but other
// registers (0x2038); only the second there still shares. Lead: what keeps the second loop's text
// apart from the first's lifetime in the base (an inlined helper's slot without markers?)
void FUN_00c24300(Object016b8300 *, Lists00c24300 *lists)
{
    Name joined; /* derived name */
    for (unsigned i = 0; i < lists->first.size(); ++i) {
        String01331840 text;
        FUN_01331840(&text, "%s%s", joined.string(), lists->first.at(i)->name24.string());
        joined = Name(text);
    }
    for (unsigned i = 0; i < lists->second.size(); ++i) {
        String01331840 text;
        FUN_01331840(&text, "%s%s", joined.string(), lists->second.at(i)->name24.string());
        joined = Name(text);
    }
    const char *text = joined.string();
    u32 hash = 0x811c9dc5;
    u32 length = strlen(text);
    for (u32 i = 0; i < length; ++i)
        hash = (hash ^ text[i]) * 0x1000193;
    lists->hash = hash;
}
