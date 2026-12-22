/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_multibase.h"
#include "tlg_game_object016cd1b0.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x5821c10]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_5821c10;

/* derived name: the creator of Object016b1640, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x180 bytes
 * are allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place: the
 * root's constructor 0xcb6310 a call, the rest inlined after it. */
Object016b9108 *FUN_0096a910(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b1640));
    D_59458a4.lock();
    D_59458a8 = D_5821c10;
    return new (memory) Object016b1640(name);
}

extern Type00503fb0 *D_58207b8; /* derived name: a wind object's type */
extern Type00503fb0 *D_5832ff8; /* derived name: ParticleGenerateObjectInformation's */
extern Type00503fb0 *D_5821208; /* derived name: ParticleRenderObjectInformation's */

/* derived names: slot 9 of the vtable at 0x16b1640, FUN_00b383d0's shape:
 * under the lock at +0x58, the request's three information objects kept once
 * each when they are of their types (the wind, the generator, the render
 * object); then the object that simulates the particles (Object016cd1b0)
 * made for this simulator and the request, and returned */
void *Object016b1640::slot9(void *context)
{
    const Request016cd1b0 *request = static_cast<const Request016cd1b0 *>(context);
    lock58.lock();
    Object016b9108 *target = request->target;
    if (target && !child40)
        child40 = isA(target, D_58207b8) ? static_cast<Class137ba70 *>(target) : 0;
    if (!child48) {
        Object016b9108 *object = request->object10;
        child48 = object && isA(object, D_5832ff8) ? static_cast<Class137ba70 *>(object) : 0;
    }
    if (!child50) {
        Object016b9108 *object = request->object18;
        child50 = object && isA(object, D_5821208) ? static_cast<Class137ba70 *>(object) : 0;
    }
    lock58.unlock();
    return new Object016cd1b0(this, *request);
}
