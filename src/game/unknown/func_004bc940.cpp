/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_valued004bc940.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004bc940 is this file's static initializer. Among its
 * objects are, after the vector constants of tlg_game_vector.h
 * (config/header_statics.base.txt), 1 list of names built from strings, each
 * destroyed by the array destructor the compiler writes for it (0x4bcb80,
 * registered with __cxa_atexit), then an empty name. */

extern const char D_156f4ab[14];
extern const char D_156f4b9[12];
extern const char D_15b953a[5];
extern const char D_15bd10e[5];

/* the table is this file's own (static): FUN_004bc570 and FUN_004bc7c0
 * read it, so its four values are stored by the initializer */
static Valued004bc940 D_57d8730[] = {
    {0, D_15bd10e}, {1, D_156f4ab}, {2, D_156f4b9}, {3, D_15b953a}};
Name D_57d8750;

/* derived names: the table of values by id at +0x38 of the record at
 * +0x108 of the object the pointer at 0x57c9390 holds (leaf_00a18070.cpp),
 * as leaf_001b3ac0.cpp reaches it */
struct Object00a18070;

struct Member057c9390_108 { /* derived name */
    u8 unknown0[0x38];
    Object00a18070 *unknown38; /* +0x38 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Member057c9390_108 *unknown108;
};

extern Object057c9390 *D_57c9390;

/* derived names: the value a key has in the table (the empty name for
 * none), and a key's value set */
Name FUN_00a18810(Object00a18070 *self, const Name &key);                    /* derived name */
void FUN_00a18640(Object00a18070 *self, const Name &key, const Name &value); /* derived name */

/* derived name: the state a name stands for: 0 for the empty name, the
 * table's value of an entry with that name, -1 for any other */
static int stateOf(const Name &name) /* derived name */
{
    if (name.index == 0)
        return 0;
    for (const Valued004bc940 &entry : D_57d8730)
        if (entry.name == name)
            return entry.value;
    return -1;
}

/* derived name: a soldier's saved state set by the name of its state in
 * the table under the key "soldier.<name>" (the empty name past the four
 * states), unless the state saved is the same, or a later one and the
 * change is not forced (FUN_00ac5eb0 and four more callers) */
// NONMATCHING: 569 bytes against 581, the base's structure: the base keeps the names' indexes in registers
// across FUN_00a18810 and FUN_00a18640 (their reference parameters read-only in its module) and spills `force`;
// the build reads them back from their slots (FUN_001b3ac0's class; neither callee is written)
void FUN_004bc570(unsigned soldier, int state, bool force) /* derived name */
{
    String01331840 text;
    FUN_01331840(&text, "soldier.%s", D_17ac870[soldier].string0);
    Name key(text);
    Name value(state < 0 || state > 3 ? D_57d8750 : D_57d8730[state].name);
    Name saved = FUN_00a18810(D_57c9390->unknown108->unknown38, key);
    if (saved == value)
        return;
    int current = stateOf(saved);
    if (current != state && (current <= state || force))
        FUN_00a18640(D_57c9390->unknown108->unknown38, key, value);
}

/* derived name: a soldier's saved state, read by the name saved under the
 * key "soldier.<name>": 0 for none (FUN_0046c710 and FUN_00457a30) */
// NONMATCHING: 391 bytes against 381, the base's structure: the key's index kept in ebx across FUN_00a18810 and
// the saved name's read once, where the build reads both back from their slots (FUN_004bc570's class)
int FUN_004bc7c0(unsigned soldier) /* derived name */
{
    String01331840 text;
    FUN_01331840(&text, "soldier.%s", D_17ac870[soldier].string0);
    Name key(text);
    Name saved = FUN_00a18810(D_57c9390->unknown108->unknown38, key);
    return stateOf(saved);
}
