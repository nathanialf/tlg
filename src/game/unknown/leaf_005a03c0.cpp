/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_device_thunk.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object01367090.h"

/* derived names: what a node of the kind FUN_005a03c0 is given keeps in
 * its owner's list, as its destructor tears it down (the members last to
 * first): six arrays of plain values from +0x0, six arrays of counted
 * references from +0x90 (0x134f620), two pairs of references at +0x120 and
 * +0x140 (FUN_01367090) and two references at +0x168 and +0x170. The
 * element types of the first six and the fields between are not traced. */
struct Value005a03c0 {            /* derived name */
    Array05943280<int> values0;   /* +0x0 */
    Array05943280<int> values18;  /* +0x18 */
    Array05943280<int> values30;  /* +0x30 */
    Array05943280<int> values48;  /* +0x48 */
    Array05943280<int> values60;  /* +0x60 */
    Array05943280<int> values78;  /* +0x78 */
    Object0134f620 references90;  /* +0x90 */
    Object0134f620 referencesa8;  /* +0xa8 */
    Object0134f620 referencesc0;  /* +0xc0 */
    Object0134f620 referencesd8;  /* +0xd8 */
    Object0134f620 referencesf0;  /* +0xf0 */
    Object0134f620 references108; /* +0x108 */
    Object01367090 pair120;       /* +0x120 */
    u8 unknown130[0x10];
    Object01367090 pair140; /* +0x140 */
    u8 unknown150[0x18];
    Ref00503fb0<Object016b9108> object168; /* +0x168 */
    Ref00503fb0<Object016b9108> object170; /* +0x170 */
};

/* derived names: a handler: the node's value in the owner's list torn
 * down in place, when the node is in the list; returns 0. Handler
 * unknown. */
int FUN_005a03c0(Owner583950 *self, void *node) /* derived name */
{
    if (self->cursor.select(node)) {
        Value005a03c0 *value = reinterpret_cast<Value005a03c0 *>(self->cursor.value());
        if (value)
            value->~Value005a03c0();
    }
    return 0;
}
