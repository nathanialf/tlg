/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b5ae8.h"

extern Type00503fb0
    *D_5821a00; /* derived name: the type the first object is asked for (0xb3f9d7) */
extern Type00503fb0 *D_5821208; /* derived name: the type the second is asked for (0xb3fa2a) */

/* derived name: 0xb3fc40, called with the object made and its maker (0xb3fc0c); not written */
void FUN_00b3fc40(Object016b5ae8 *object, Object016b5a40 *maker);

/* derived names: slot 9 of the vtable at 0x16b5a40, FUN_00b3de50's shape: under the lock at +0x50 the request's two objects kept once,
 * each when it is of its type; then an object (Object016b5ae8, 0x118 bytes) made for this set and the request, and returned */
// NONMATCHING: 857 bytes against 857, 188 of 201 instructions in place (round 2802C, a mini): the base
// stores the vptr at +0x38 by itself and +0x40 to +0x58 in one store (0xb3fbc8, 0xb3fbfc), this text
// +0x38 to +0x50 in one and +0x58 by itself
void *Object016b5a40::FUN_00b3f8e0(void *context)
{
    const Request016b5ae8 *request = static_cast<const Request016b5ae8 *>(context);
    lock50.lock();
    if (!child40) {
        Object016b9108 *first = request->target;
        child40 = first && isA(first, D_5821a00) ? static_cast<Class137ba70 *>(first) : 0;
    }
    if (!child48) {
        Object016b9108 *second = request->second;
        child48 = second && isA(second, D_5821208) ? static_cast<Class137ba70 *>(second) : 0;
    }
    lock50.unlock();
    Object016b5ae8 *object = new Object016b5ae8(this, *request);
    FUN_00b3fc40(object, this);
    return object;
}
