/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00b89eb0.h"

#include "tlg_game_jscomputecontext.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_object016baa48.h"

/* derived names: the object's resource (+0x20) filled from a buffer
 * object of kind 1 or 2 once per renderer stamp (+0x3c0, kept at +0x38):
 * mapped through the context's slot 19 (type 4, the flag when the last
 * argument is set, the source's bytes), its words copied, unmapped by slot
 * 25; the stamp kept even when the map fails. The context is the base:
 * slots 19 and 25 are called virtually. */
// NONMATCHING: 116/120, 425 bytes for 425 (round 1544E, 2 compiles): one spill's place, the base
// stores the stamp (rax, to [rbp-0x48]) between the count's load and the imul, this build after the
// `test ebx, ebx; je` on the nonzero path (the same instruction four lines later); reading the stamp
// first changes nothing
void Object016b7108::FUN_00b89d00(JsContext *context, const Object016baa48 *source, int unknown3)
{
    if (source->kind != 1 && source->kind != 2)
        return;
    void *stamp = D_5835fb0->frame3c0;
    if (stamp == unknown38)
        return;
    const u32 size = source->count * source->stride;
    if (size == 0)
        return;
    JsMappedSubresource mapped;
    if (context->slot19(static_cast<Object016c3be0 *>(shared20), 0, 4, unknown3 != 0, size,
                        &mapped) >= 0) {
        const u32 *from = static_cast<const u32 *>(source->data().block);
        u32 *to = static_cast<u32 *>(mapped.pData);
        for (u32 i = 0; i < size / 4; ++i)
            to[i] = from[i];
        context->slot25(static_cast<Object016c3be0 *>(shared20), 0);
    }
    unknown38 = stamp;
}

/* derived names: every slot of the object's set that has an object of its
 * own is filled from the slot at the same place of the source's set: the
 * three parts (the first is always there; the objects are read before the
 * first call), then the array's elements, a source without that element
 * giving null. Called from FUN_005330f0 with the device context and 0. */
// NONMATCHING: 277 bytes against 293, every instruction's shape the base's;
// the residual is one allocation: the base keeps the last argument in a
// register (r15d, then r14d) with the object on the frame until the loop
// and the select's zero written again at each use (`mov edx, 0` twice at
// 0xb8a3e5), this build keeps the object in r12 and the zero in r14 with
// the last argument on the frame. Four compiles.
void Object00b89eb0::FUN_00b8a310(JsDeviceContext *context, Object00b8a230 *source, int unknown3)
{
    Object00b8a230 *set = unknown20;
    Object016b7108 *first = set->unknown48->object();
    Object016b7108 *second = set->unknown50 ? set->unknown50->object() : 0;
    Object016b7108 *third = set->unknown58 ? set->unknown58->object() : 0;
    if (first)
        first->FUN_00b89d00(context, source->unknown48, unknown3);
    if (second)
        second->FUN_00b89d00(context, source->unknown50, unknown3);
    if (third)
        third->FUN_00b89d00(context, source->unknown58, unknown3);
    for (unsigned i = 0; i < unknown20->unknown60.size(); ++i) {
        const Object016baa48 *defaultSlot = D_5938c40->unknown38->unknown20;
        Object016baa48 *element = unknown20->element(i);
        if (element != defaultSlot && element && element->object()) {
            Object016baa48 *from = source->element(i);
            element->object()->FUN_00b89d00(context, from != defaultSlot ? from : 0, unknown3);
        }
    }
}
