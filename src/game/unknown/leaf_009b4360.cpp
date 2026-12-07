/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_009b4360: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b1898.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x58223a0]; mov [0x59458a8], rax` before the
 * constructor's call) */
extern Type059458a8 *D_58223a0;

/* derived name: the creator of Object016b1898, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x40 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place. */
Object016b9108 *FUN_009b4360(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b1898));
    D_59458a4.lock();
    D_59458a8 = D_58223a0;
    return new (memory) Object016b1898(name);
}

/* derived names: slot 6, Object016b1850's body over this class's fields:
 * for no node, a result of 1 with no references; else 1 with the
 * references at +0x28 and +0x30 when the node's component of the type
 * D_57fd340 points to answers slot 9 with the int at +0x38, and 0 with the
 * two the other way round otherwise */
Object01382e60 Object016b1898::slot6(Object016b85e0 *node, void *)
{
    if (!node)
        return Object01382e60(1, Ref00503fb0<Object016b9108>(), Ref00503fb0<Object016b9108>());
    Component009f0ae0 *component =
        static_cast<Component009f0ae0 *>(static_cast<Object016b9108 *>(node->component(D_57fd340)));
    if (component && component->slot9() == unknown38)
        return Object01382e60(1, held28, held30);
    return Object01382e60(0, held30, held28);
}
