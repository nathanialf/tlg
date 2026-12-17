/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_multibase.h"
#include "tlg_game_name.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016ba730.h"
#include "tlg_game_object016c79e0.h"
#include "tlg_game_objects057c9390.h"
#include "tlg_libc.h"
#include "tlg_math.h"

extern const Type00503fb0 *D_58208d8; /* derived name: the particle entity's type */

/* derived name: appends a reference to the renderable to the registry's
 * array (tlg_game_array.h's push; the growth is the header's); the body is
 * FUN_001b59d0's byte for byte. Never inlined (D106): its only references
 * are the two calls of FUN_00958920 (0x958a3a, 0x958aa1), which sees its
 * body: the release after the call reads the counter through the raise's
 * address (`cmp dword ptr [rbx], 0xdeadc0de` at 0x958a47, rbx = the object
 * + 8 from 0x958a2a), as only a callee known not to keep the reference
 * allows */
NOINLINE void FUN_009526a0(Array05943280<Ref00503fb0<Object016ba190>> *array,
                           const Ref00503fb0<Object016ba190> &value) /* derived name */
{
    array->push(value);
}

/* slot 7 (FUN_00958920): the object puts itself on the registry's
 * renderables under the array's lock (0x95894c to 0x958ab7); then, when its
 * node is a particle entity and its sort key is unset (-1.0f, as the
 * constructor and slot 8 leave it), the key is made from the node's distance
 * to the world's camera, its own +0xf8, its name's hash and the entity's
 * sortID (0x958abd to 0x958bf0) */
void Object016c7b78::FUN_001af750()
{
    Member057c9390_a8 *registry = D_57c9390->unknowna8;
    registry->renderables40.lock.lock();
    FUN_009526a0(&registry->renderables40, Ref00503fb0<Object016ba190>(this));
    registry->renderables40.lock.unlock();

    Object016b85e0 *entity = node;
    if (entity && entity->isKindOf(D_58208d8) && unknownfc == -1.0f) {
        const Object016b85e0 *camera =
            static_cast<Object016b85e0 *>(D_5938c40->world->Camera.get());
        const float x = entity->unknown120.x - camera->unknown120.x;
        const float y = entity->unknown120.y - camera->unknown120.y;
        const float z = entity->unknown120.z - camera->unknown120.z;
        const float distance = sqrtf(x * x + y * y + z * z);
        unknownfc = distance * 0.1f + 10001.0f -
                    (unknownf8 * 0.01f + D_17ac870[name.index].hash8 * (0.01f / 4294967296.0f) +
                     static_cast<Object016c79e0 *>(entity)->getSortID() * 1000.0f);
    }
}

/* slot 8 (FUN_00958c20): the sort key unset, the index at +0x104 handed
 * back to the renderer's record (FUN_00b88940), then the object's reference
 * taken out of the registry's renderables under the array's lock, when it
 * is there */
// NONMATCHING: 27/188 704 B (base 720): the lock's fast path; the base's (0x958c89) sets the null
// flag (`test r14, r14; sete al`) and jumps to the raise past its null test, ours folds the flag to 0
// (FUN_00b4b730's and FUN_00506cb0's class)
void Object016c7b78::slot8()
{
    unknownfc = -1.0f;
    FUN_00b88940(&D_5835fb0->record45f0, unknown104);
    Member057c9390_a8 *registry = D_57c9390->unknowna8;
    registry->renderables40.lock.lock();
    const int index = registry->renderables40.indexOf(Ref00503fb0<Object016ba190>(this));
    if (index != -1)
        registry->renderables40.removeAt(index);
    registry->renderables40.lock.unlock();
}
