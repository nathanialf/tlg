/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_objectlist.h"
#include "tlg_game_object01388080.h"

void FUN_00cf8120(Object016b9108 *object); /* derived name */

/* derived name: the component taken into the list with a reference of the
 * list's own (leaf_013b0db0.cpp) */
void FUN_013b0db0(ObjectList00ce2900<PhysicsExt> *list, PhysicsExt *component);

/* derived names: a component in no list yet (neither link set, 0xce2526
 * and 0xce2531) is taken into the queue's list for its physicsType, the
 * list holding a reference of its own; the PhysicsWorldExt replaces the
 * queue's one. Then a volume's shape (+0x68) of a rigid body, an overlap
 * sensor or a character proxy (physicsType 0 to 2: `cmp dword [rax+0x50],
 * 2; ja` at 0xce2725, the component read again from the reference) is
 * handed to FUN_00cf8120. PhysicsExt's slot 7 (leaf_00cebe40.cpp) calls it */
void FUN_00ce2500(CommandQueue05938c40 *queue, const Ref00503fb0<PhysicsExt> &component)
{
    if (!component.get()->next && !component.get()->pprev) {
        switch (component.get()->physicsType) {
        case 0:
        case 1:
            FUN_013b0db0(&queue->objects30, component.get());
            break;
        case 2: {
            CharacterProxyExt *proxy = static_cast<CharacterProxyExt *>(component.get());
            addReference(proxy);
            queue->characterProxies.add(proxy);
            break;
        }
        case 4:
            FUN_013b0db0(&queue->constraints, component.get());
            break;
        case 6:
            queue->physicsWorld.set(static_cast<Object016b9958 *>(component.get()));
            break;
        case 7:
            FUN_013b0db0(&queue->objectsa0, component.get());
            break;
        }
    }
    switch (component.get()->physicsType) {
    case 0:
    case 1:
    case 2:
        if (Object016b9108 *shape = static_cast<VolumeExt *>(component.get())->PhysicsShape.get())
            FUN_00cf8120(shape);
        break;
    }
}
