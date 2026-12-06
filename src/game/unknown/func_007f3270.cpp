/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived names: FUN_007f3270 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_58199e0(D_15cb5dd, false);
Name D_58199e4(D_15cb5e6, false);

/* derived names: the stage the game record's member at +0x108 holds at
 * +0x38, as read here: its name at +0x24 */
struct Stage057c9390 { /* derived name */
    u8 unknown0[0x24];
    Name name; /* +0x24 */
};

struct Member057c9390_108 { /* derived name */
    u8 unknown0[0x38];
    Stage057c9390 *stage; /* +0x38 */
};

struct Game057c9390 { /* derived name */
    u8 unknown0[0x108];
    Member057c9390_108 *unknown108; /* +0x108 */
};

extern Game057c9390 *D_57c9390;

/* derived name: the name of the current stage, a copy */
static inline Name stageName() /* derived name */
{
    return D_57c9390->unknown108->stage->name;
}

/* derived names: the object a name names here, of the type the pointer at
 * 0x5948b00 holds: a position at +0xf0, a rotation at +0x110 */
struct Object007efc40 : Object016b9108 { /* derived name */
    u8 unknown24[0xcc];
    Vec4 position; /* +0xf0 */
    u8 unknown100[0x10];
    Vec4 rotation; /* +0x110 */
};

extern const Type00503fb0 *D_5948b00; /* derived name: the object's type */

/* derived name: the object a name names, null for the empty name */
static inline Object007efc40 *findObject(const Name &name) /* derived name */
{
    if (name.index == 0)
        return 0;
    return findNamed<Object007efc40>(name, D_5948b00);
}

/* derived names: the owner FUN_007efc40 resets: the name of the object it
 * follows at +0x2e44, its position at +0x2e50 and rotation at +0x2e60 */
struct Owner007efc40 { /* derived name */
    u8 unknown0[0x2e44];
    Name target; /* +0x2e44 */
    u8 unknown2e48[8];
    Vec4 position; /* +0x2e50 */
    Vec4 rotation; /* +0x2e60 */
};

/* derived name: the position cleared and the rotation made the w axis,
 * then both taken from the object the owner's name (or, with none, the
 * stage's) names when there is one, twice; the name assigned to an empty
 * one (nothing raised for the empty name: `test rax, rax` before the
 * `lock inc` at 0x7efca4) */
// NONMATCHING: 528 of 583 bytes; in a probe module with kindOf (func_00503fb0.cpp) the name, the lanes and both lookups are the base's but the second lookup keeps the first one's record (the base reads it again after the stores) and the release at the end is a tail jump (the base's `call`: some local escaped at the unit stage, perhaps stageName() out of line); single-unit the walk is a call and the thread's flag general-dynamic
void FUN_007efc40(Owner007efc40 *self) /* derived name */
{
    self->position = _mm_setzero_ps();
    setLanes(self->rotation, VECTOR_W);
    Name name;
    if (self->target.index != 0)
        name = self->target;
    else
        name = stageName();
    if (Object007efc40 *object = findObject(name)) {
        self->position = object->position;
        self->rotation = object->rotation;
    }
    if (Object007efc40 *object = findObject(name)) {
        self->rotation = object->rotation;
        self->position = object->position;
    }
}
