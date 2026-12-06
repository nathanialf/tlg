/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* derived name: the record of Object016cd3f8's type (leaf_00991bf0.cpp) */
extern Type00503fb0 *D_58222f8;

/* derived name: the names of the four kinds of hang target, what follows
 * "HangTarget" in an object's name. The base reaches it with a `lea`
 * (0xf8c7d0): it is this file's own (D17), four string pointers to be
 * generated (D18: `D_16c2ae0 char* 4` in config/data_schema.base.txt and its
 * row in config/data.base.txt, then `static const char *D_16c2ae0[4]` over
 * gen/D_16c2ae0.inc). Declared only while the function is a draft, so no
 * data row rides on it. */
extern const char *D_16c2ae0[4];

/* derived name: an object of the type at 0x58222f8 made under a name
 * (mode 0); the type is read after the name is made */
static inline Object016cd3f8 *makeTarget(Object05945a38 *objects, const Name &name)
{
    return static_cast<Object016cd3f8 *>(FUN_00cbc5a0(objects, D_58222f8, name, 0));
}

/* derived name: a reference to a new object of the type at 0x58222f8,
 * named "HangTarget" and its kind's name (no name past the four kinds),
 * with the fields its kind gives: kinds 2 and 3 set the word at +0x34,
 * the others give the word at +0x44 3. The table of objects is read
 * before the name is formatted. */
// NONMATCHING: single-unit the name's index is read again after FUN_00cbc5a0 (its address is the
// call's argument); with that function's unit in the same module (a probe of the two units, round
// 873C, the table defined here) 77/89 and 349 bytes both. Left there: the made object is read back
// from the reference after the count's raise (`mov rbx, [r14]`; the base keeps the call's result in
// rbx and raises through rax), the stores of 1 at +0x30 and 0 at +0x2c are one 64-bit store here and
// two in the base, and the reference and the kind are in r14 and r15, the base's r15 and r14.
void FUN_00f8c790(Ref00503fb0<Object016cd3f8> *reference, int kind) /* derived name */
{
    Object05945a38 *objects = D_5945a38;
    String01331840 text;
    FUN_01331840(&text, "HangTarget%s", (unsigned)kind < 4 ? D_16c2ae0[kind] : 0);
    Object016cd3f8 *target =
        (new (reference) Ref00503fb0<Object016cd3f8>(makeTarget(objects, Name(text))))->get();
    target->unknown30 = 1;
    target->unknown2c = 0;
    if (kind == 2 || kind == 3)
        target->unknown34 = 1;
    else
        target->unknown44 = 3;
    target->unknown24 = 0;
}
