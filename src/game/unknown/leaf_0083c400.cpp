/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_counted00597bd0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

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

/* derived name: appends a reference to the object to the array
 * (FUN_00597bd0, the array's push) when its name is one of five */
void FUN_0083c400(Object0083c400 *object, Array05943280<Ref00503fb0<Counted00597bd0>> *array)
{
    const Name names[] = {Name(D_15cafdf, false), Name(D_15cb031, false), Name(D_15cb083, false),
                          Name(D_15cb0d0, false), Name(D_15ca27a, false)};
    for (unsigned i = 0; i < 5; ++i) {
        if (object->name210 == names[i]) {
            array->push(Ref00503fb0<Counted00597bd0>(object));
            break;
        }
    }
}
