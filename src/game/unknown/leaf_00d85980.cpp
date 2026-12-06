/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016baa48.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type of the buffer objects made here (`mov rsi,
 * [0x5949608]`) */
extern Type00503fb0 *D_5949608;

/* derived name: the name the next buffer object is made under, empty for
 * none (`cmp byte [0x593a310], 0` before it is interned as a copy) */
extern char D_593a310[];

/* derived names: a buffer object of count elements of stride bytes made
 * under the current name and filled from data (kind 1 when dynamic is
 * set), its buffer's bit 2 and its bit 0 of +0x80 set, and the buffer's bit
 * 3 with flag; null for no elements. Called from FUN_00d826c0, six times. */
// NONMATCHING: 322 bytes against 328, the order and every call the base's;
// the residual is the allocation around the name: the base keeps the owner
// (D_5945a38) in r14, the register of the result, and the name's index in
// r15 with its empty 0 set at the entry (`xor r15d, r15d; mov r14d, 0`
// before the count's test), this build spills the owner to the frame and
// keeps the index in r14 (3 compiles, round 1040E)
Object016baa48 *FUN_00d85980(unsigned count, unsigned stride, const void *data, int flag,
                             int dynamic) /* derived name */
{
    Object016baa48 *object = 0;
    if (count) {
        object = static_cast<Object016baa48 *>(
            D_5945a38->object(Name(Name::intern(D_593a310)), D_5949608));
        FUN_00d662a0(object, dynamic != 0, count, stride, data, 0, 0, 0);
        object->buffer.flags |= 4;
        object->unknown80 |= 1;
        if (flag)
            object->buffer.flags |= 8;
    }
    return object;
}
