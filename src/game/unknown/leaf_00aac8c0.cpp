/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived names: a script C function: FUN_00aac4b0 with bit 10 of the
 * flags at +0xac in place of bit 2 (leaf_00aac4b0.cpp) */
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

class Object00aac4b0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x88];
    u32 unknownac; /* +0xac: flags */
};

extern Type00503fb0 *D_582a300; /* derived name: the class asked for */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

int FUN_00aac8c0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_582a300)) {
        pushNumber(state, 1);
        return (static_cast<Object00aac4b0 *>(object)->unknownac >> 10) & 1;
    }
    return 0;
}
