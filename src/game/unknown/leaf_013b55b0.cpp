/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rdnode.h"

/* RdNode's complete destructor (tlg_game_rdnode.h; its vtable is at
 * 0x16d2118, stored by the creator FUN_00d0daf0): it stores the vtable,
 * releases its boneName at +0x23c, then tail-calls its base's destructor
 * (0xc55550). FUN_013b5610, slot 1, is the deleting one. The destructor is
 * the class's key function, so this file emits the vtable. */
RdNode::~RdNode() {}

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x59473c0]; mov [0x59458a8], rax` before the
 * constructor's call); registered as "RdNode" */
extern Type059458a8 *D_59473c0;

/* derived name: the creator of RdNode, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x350 bytes are
 * allocated, the creation lock taken, the type's record left for
 * Object016b9108's constructor, and the object constructed in place. */
Object016b85e0 *FUN_00d0daf0(void *, const Name &name)
{
    void *memory = operator new(sizeof(RdNode));
    D_59458a4.lock();
    D_59458a8 = D_59473c0;
    return new (memory) RdNode(name);
}
