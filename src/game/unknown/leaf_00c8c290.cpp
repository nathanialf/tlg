/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_hks.h"

/* derived names: a reader of one argument of the frame (as
 * leaf_00c91140.cpp's): the state, a null pointer, the argument as an index
 * from the top and two ints cleared. 0x20 bytes. The class its callers
 * construct, the same definition: with its constructor the class is not a
 * POD and its type carries the tail padding as a byte array, which puts the
 * reader beside the stack protector's guard, above the object (0xe77528) */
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

/* derived name: reads the reader's argument as an object: a string names it
 * (the record of its name's entry, when this thread may use it), a user
 * value (tag 7) holds a handle past its block and a light one (tag 2) points
 * to one, the handle's object taken. The object is cleared first: anything
 * else leaves it null. FUN_00c91760's two cases for the object alone (the
 * string's case written first: `cmp eax, 7` tested first; the user value's
 * cases tested light first) */
// NONMATCHING: 174/201, 733 bytes against 736 (round 608D): every instruction the base's but r12 to r15 (the
// object r14 where the base has r12, the name's index r12 for r14, the record r13 for r15, the object found r15
// for r13); the TLS read is the linker's relaxation. Greedy assigns the object (a copy of rsi, hinted, the whole
// function) first, to r14; the base gave the index and the record r14 and r15 before it. Its parameters nocapture
// (the reader readonly) in the module, for its 335 callers. The assignment follows block frequency (scratch d608
// notes): weighting the name's zero test 1:30 or more on the link-stage IR gives the base's record and found
// registers, and with the type switch's default heavier too the base's object and index; no source weighting found
void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object)
{
    *object = 0;
    HksObject *value;
    if (indexToHksObjectUnchecked(reader->state, reader->index, &value))
        return;
    int type = value->type & 0xf;
    if (type == 9 || type == 10)
        type = 6;
    if (type == 4) {
        Name name = nameArgument(reader->state, reader->index);
        if (name.index) {
            Object016b9108 *record = static_cast<Object016b9108 *>(D_17ac870[name.index].record18);
            Object016b9108 *found = 0;
            if (record && ((record->flags16 & 4) || threadMayUse()))
                found = record;
            *object = found;
        }
    } else if (type == 7) {
        if (indexToHksObjectUnchecked(reader->state, reader->index, &value))
            return;
        const PropertyHandle00c91760 *pair;
        switch (value->type & 0xf) {
        case 7:
            pair = reinterpret_cast<const PropertyHandle00c91760 *>(
                static_cast<HksUserdata *>(value->value.pointer) + 1);
            break;
        case 2:
            pair = static_cast<const PropertyHandle00c91760 *>(value->value.pointer);
            if (!pair)
                return;
            break;
        default:
            return;
        }
        *object = pair->object;
    }
}
