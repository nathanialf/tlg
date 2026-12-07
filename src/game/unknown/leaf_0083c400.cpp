/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: an object counted by the references an array holds
 * (leaf_00597bd0.cpp's) */
struct Counted00597bd0 : Counted00c14bc0 { /* derived name */
};

void FUN_00597bd0(Array05943280<Ref00503fb0<Counted00597bd0>> *array,
                  const Ref00503fb0<Counted00597bd0> &value); /* derived name */

/* derived names: the object, its name at +0x210 */
struct Object0083c400 : Counted00597bd0 { /* derived name */
    u8 unknownc[0x204];
    Name name210; /* +0x210 */
};

/* the five names the object's name is compared with (four of 12
 * characters, one of 8) */
extern const char D_15cafdf[13];
extern const char D_15cb031[13];
extern const char D_15cb083[13];
extern const char D_15cb0d0[13];
extern const char D_15ca27a[9];

/* derived name: appends a reference to the object to the array when its
 * name is one of five */
// NONMATCHING: 3 compiles (round 1255C). Single-unit 64/177 (the reference read again after the
// append). In a mini with leaf_00597bd0.cpp (c1255/p400.sh) 110/174, 634 bytes for 637: the reload
// folds, but the release compares the count at `[obj+8]` where the base reuses the raise's address
// (`lea rbx, [r13+8]` ... `cmp [rbx], 0xdeadc0de`: leaf_00c20c00.cpp's class, two GEPs of the count
// surviving), and with it the object and the names take other registers (the base spills the second
// and third names). With the append as array->push() in this unit it is inlined (755 bytes).
void FUN_0083c400(Object0083c400 *object, Array05943280<Ref00503fb0<Counted00597bd0>> *array)
{
    Name first(D_15cafdf, false);
    Name second(D_15cb031, false);
    Name third(D_15cb083, false);
    Name fourth(D_15cb0d0, false);
    Name fifth(D_15ca27a, false);
    if (object->name210 == first || object->name210 == second || object->name210 == third ||
        object->name210 == fourth || object->name210 == fifth)
        FUN_00597bd0(array, Ref00503fb0<Counted00597bd0>(object));
}
