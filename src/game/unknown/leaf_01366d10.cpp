/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the 0xa0-byte element of the array at +0x18 below: a name
 * and a counted reference; the rest not traced */
struct Entry01366d10 /* derived name */
{
    Name name0;                        /* +0x0 */
    Ref00503fb0<Object016b9108> held8; /* +0x8 */
    u8 unknown10[0x90];
};

/* derived names: a record FUN_00712f40 destroys (its body not traced): four
 * arrays, of names, of the entries above, and two of values with no
 * destructor (their elements not traced) */
struct Record01366d10 /* derived name */
{
    ~Record01366d10();

    Array05943280<Name> names0;             /* +0x0 */
    Array05943280<Entry01366d10> entries18; /* +0x18 */
    Array05943280<u32> unknown30;           /* +0x30 */
    Array05943280<u32> unknown48;           /* +0x48 */
};

/* derived name: the arrays destroyed, last first */
Record01366d10::~Record01366d10() {}
