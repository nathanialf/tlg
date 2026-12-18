/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lib_unknown.h"
#include "tlg_game_object016be490.h"
#include "tlg_game_object016c9fe8.h"

/* derived name: a packfile's contents loaded in place (0x17e350, the
 * library's; the type registry and the error details not given here): the
 * load FUN_0017e860 undoes */
void *FUN_0017e350(void *packfileData, int packfileSize, const hkTypeInfoRegistry *registry,
                   SerializeErrorDetails *errorOut); /* derived name */

/* derived names: the function at 0x16be4c8 (+0x38 from the vtable stored at
 * 0x16be490), FUN_00e9a860's counterpart: a resource's contents loaded once
 * (the list at +0x58 left as it is when there is one): a list with one
 * object for each of the resource's entries, each loaded in place from the
 * buffer's packfile, or else the shape data Havok builds (FUN_000ea610, no
 * simd tree, a tolerance of 1e-7) over a geometry made on the stack for
 * the entry and let go after it. The object itself is not read. */
// NONMATCHING: 61/149, 614 bytes as the base's (mini with leaf_013cca90.cpp): the entry's index
// (`mov ebx, r13d` in both arms, 0xe9a6f2 and 0xe9a767) is kept for the store after the call
// (0xe9a797), where the build widens it again after the call: the base's GVN made it one value
// (PRE over the constructor's two arms) while the arms were still four, as the reloads of +0x70
// show; the build inlines the constructor only at the link here
void FUN_00e9a5f0(Object016be490 *, Object016b9b20 &resource, Buffer00e9a860 *buffer,
                  int loadedInPlace)
{
    if (resource.loaded58) {
        return;
    }
    List00e9a860 *list = new List00e9a860();
    list->count = resource.view.count20;
    list->objects = new hkReferencedObject *[list->count];
    if (loadedInPlace) {
        for (u32 i = 0; i < list->count; i++) {
            list->objects[i] = static_cast<hkReferencedObject *>(FUN_0017e350(
                hkAddByteOffset(static_cast<void *>(buffer), buffer->packfiles[i].offset),
                buffer->packfiles[i].size, 0, 0));
        }
    } else {
        for (u32 i = 0; i < list->count; i++) {
            Object016c9fe8 geometry(&resource, i);
            list->objects[i] = FUN_000ea610(&geometry, false, 1e-7f, 0);
        }
    }
    resource.loaded58 = list;
}
