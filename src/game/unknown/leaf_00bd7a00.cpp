/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_jscomputecontext.h"
#include "tlg_game_object00b89eb0.h"

/* derived names: a compute pass over the set's object (made for the set
 * the first time): the shader resource views of its second and first parts'
 * objects bound at slots 0 and 1, the renderer's shader at +0x1428 set, and
 * one group of 64 dispatched for each 64 triples of the count, waited on.
 * Called from FUN_008f5910. */
void FUN_00bd7a00(JsComputeContext *context, Object00b8a230 *set, unsigned count) /* derived name */
{
    Object00b89eb0 *object = objectFor(set);
    JsShaderResourceView *views[2];
    views[0] = object->unknown20->unknown50->object()->getShaderResourceView();
    views[1] = object->unknown20->unknown48->object()->getShaderResourceView();
    context->CSSetShaderResources(0, 2, views);
    context->setComputeShader(D_5835fb0->shader1428, 0, 0);
    context->DispatchAndWait((count / 3 + 63) / 64, 1, 1);
}
