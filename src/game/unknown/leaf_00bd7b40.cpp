/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_jscomputecontext.h"
#include "tlg_game_object00b89eb0.h"

/* derived names: FUN_008f5910's object, as far as this reads it: a shader
 * resource view at +0x378 (not traced further) */
struct Owner00bd7b40 { /* derived name */
    u8 unknown0[0x378];
    JsShaderResourceView *view378; /* +0x378 */
};

/* derived names: FUN_00bd7a00's sibling, also called from FUN_008f5910: the
 * unordered access view at slot 0 cleared, the owner's view bound at slot 0
 * of the shader resources (slot 1 empty), the unordered access view of the
 * set's object's first part bound at slot 0, the renderer's shader at
 * +0x1438 set, and one group dispatched for each 64 of the count, waited
 * on. */
// NONMATCHING: frame layout only, every instruction the base's: the base's
// frame is 0x38 bytes with the view's slot at rbp-0x50 and eight unused
// bytes at rbp-0x48 below the views (rbp-0x40), this build's 0x28 with the
// view's slot at rbp-0x48. One variable for both binds is the base's (it
// keeps `lea r13, [rbp-0x50]` for both calls); two variables give two
// slots. Two compiles.
void FUN_00bd7b40(Owner00bd7b40 *self, JsComputeContext *context, Object00b8a230 *set,
                  unsigned count) /* derived name */
{
    Object00b89eb0 *object = objectFor(set);
    JsUnorderedAccessView *uav = 0;
    context->CSSetUnorderedAccessViews(0, 1, &uav, 0);
    JsShaderResourceView *views[2] = {self->view378, 0};
    context->CSSetShaderResources(0, 2, views);
    uav = object->unknown20->unknown48->object()->getUnorderedAccessView();
    context->CSSetUnorderedAccessViews(0, 1, &uav, 0);
    context->setComputeShader(D_5835fb0->shader1438, 0, 0);
    context->DispatchAndWait((count + 63) / 64, 1, 1);
}
