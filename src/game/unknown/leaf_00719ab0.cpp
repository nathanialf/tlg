/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"
#include "tlg_game_object016b85e0.h"

/* derived name: slot 7: the base's slot 7 first; then, with +0xc00 set and
 * an object at +0xbf8 and a node at +0x28, the object renamed
 * "<its name>_<the node's name>" unless its name already holds the node's
 * (FUN_00cbc2d0 with the name of the formatted text) */
void Object016ac7c8::FUN_001af750()
{
    PhysicsExt::FUN_001af750();
    if (bodyc00.get() && Entity.get() && node) {
        const char *name = Entity.get()->name.string();
        const char *nodeName = node->name.string();
        if (!strstr(name, nodeName)) {
            String01331840 text("%s_%s", name, nodeName);
            FUN_00cbc2d0(D_5945a38, Entity.get(), Name(text));
        }
    }
}

/* derived name: the node held, a reference taken while it is read. It has
 * no address of its own: the link takes it in line at its calls in
 * FUN_00aba240 and FUN_00403630, which test the answer once more after the
 * reference is dropped (`test r14, r14` at 0xaba3cd and at 0x403cb2) */
Object016b85e0 *Object016ac7c8::entity() const
{
    Ref00503fb0<Object016b85e0> entity(Entity);
    return entity.get();
}
