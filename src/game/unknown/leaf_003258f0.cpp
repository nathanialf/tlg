/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016a8618.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x57cd930]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_57cd930;

/* derived name: the creator of Object016a8618, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x100 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place by its
 * constructor 0x325a50, which is not inlined. */
Object016b9108 *FUN_003258f0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016a8618));
    D_59458a4.lock();
    D_59458a8 = D_57cd930;
    return new (memory) Object016a8618(name);
}

/* "CondorAi2TailHangdown"'s constructor (0x325a50): nothing hangs, the
 * lengths at their defaults, the parts' arrays emptied and the rope's 25
 * points at the origin */
Object016a8618::Object016a8618(const Name &name) : Object016b9108(name)
{
    hangdownState = 0;
    actionCommand = 0;
    unknown30 = 0;
    attachSpan = 0.15f;
    unknown34 = 0.15f;
    termCheckHeight = 2.0f;
    unknown64 = 0;
    unknown40.set(0.0f, 0.0f, 0.0f, 0.0f);
    unknown50.set(0.0f, 0.0f, 0.0f, 0.0f);
    restLength = 0.1f;
    held70.clear();
    bodies78.clear();
    bodies.clear();
    nodes.clear(0);
    for (int i = 0; i < 25; ++i)
        points.push(Rotation01225c30());
    active = 0;
    enableDebug = 0;
    pool.clear();
}
