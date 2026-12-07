/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived names: a script C function (its address is not stored where a
 * table was found): reads its first argument as an object through
 * FUN_00c8c290 with a reader of the frame (as leaf_003e7260.cpp's); when the
 * object's class chain (+0x18, each class's parent at +0) reaches the class
 * the pointer at 0x57d4a68 holds and its int at +0x30 is not 0, takes the
 * pointer at +0x28 of the record two links down (+0x350, +0x50, +0x50, null
 * when the middle one is), and pushes it (or null) through FUN_00c89360;
 * returns 1. */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index =
            -(int)((unsigned long)((char *)state_->top - (char *)state_->base) / sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

struct Leaf0046bc50 { /* derived name */
    u8 unknown0[0x28];
    Object016b9108 *unknown28; /* +0x28 */
};

struct Link0046bc50 { /* derived name */
    u8 unknown0[0x50];
    Leaf0046bc50 *unknown50; /* +0x50 */
};

struct Middle0046bc50 { /* derived name */
    u8 unknown0[0x50];
    Link0046bc50 *unknown50; /* +0x50 */
};

class Object0046bc50 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0xc];
    int unknown30; /* +0x30 */
    u8 unknown34[0x31c];
    Middle0046bc50 *unknown350; /* +0x350 */
};

extern Type00503fb0 *D_57d4a68; /* derived name: the class asked for */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

// NONMATCHING: the class walk as leaf_0048fd50.cpp's (the parked unrotated loop); the reader's
// stores are the base's with the object declared first. Round 1264D, mini with func_00503fb0.cpp:
// 23/60, 214 bytes against 200: the null value is made before the read's test (`xor esi, esi;
// test rax, rax`), the base tests first and makes it on the failure edges
int FUN_0046bc50(lua_State *state) /* derived name */
{
    Object016b9108 *read = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &read);
    Object016b9108 *value = 0;
    if (read && read->isKindOf(D_57d4a68) && static_cast<Object0046bc50 *>(read)->unknown30 != 0) {
        Link0046bc50 *link = static_cast<Object0046bc50 *>(read)->unknown350->unknown50;
        if (link)
            value = link->unknown50->unknown28;
    }
    FUN_00c89360(state, value);
    return 1;
}
