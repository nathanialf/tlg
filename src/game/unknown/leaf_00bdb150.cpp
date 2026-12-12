/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_jsbuffer.h"
#include "tlg_game_jscontext.h"
#include "tlg_game_object00b89eb0.h"
#include "tlg_game_object00bdb150.h"

/* derived names: the pass's constants written from the block, the record
 * and the renderer and sent to its buffer, then three compute shaders of
 * the renderer run: one group, the size's groups, and +0x58 groups by the
 * size's second; the views and the shader are unbound after. FUN_00b9ced0
 * calls it (0xba5e28) with the renderer's context. */
void Object00bdb150::FUN_00bdb150(JsContext *context, JsShaderResourceView *view0,
                                  JsShaderResourceView *view1, JsShaderResourceView *view2,
                                  const Record00bdb150 *record, const Block00bdb150 *block)
{
    const Target00bdb150 *target = block->target298;
    const Matrix00bdb150 matrix = block->matrix0;
    const Rows00bdb150 rows = transposed(block->matrix80);
    constants.matrix0 = matrix;
    constants.rows40 = rows;
    constants.unknown70 = Int4x00bdb150(target->unknown1f8, target->unknown1fc, target->unknown1f0,
                                        target->unknown1f4);
    const int across = size[0];
    const int down = size[1];
    constants.size[0] = across;
    constants.size[1] = down;
    constants.size[2] = size[2];
    constants.size[3] = size[3];
    constants.unknown90 = D_5835fb0->unknown31a0;
    constants.unknowna0 = Int4x00bdb150(record->unknown18, record->unknown40, 0, 0);
    context->UpdateSubresource(buffer150, 0, 0, &constants, 0, 0);

    JsBuffer *buffers[1] = {buffer150};
    context->CSSetConstantBuffers(0, 1, buffers);

    JsUnorderedAccessView *firstAccess[3] = {access70, access98, access80};
    context->CSSetUnorderedAccessViews(0, 3, firstAccess, 0);
    JsShaderResourceView *firstViews[7] = {view0,
                                           view1,
                                           view2,
                                           D_5835fb0->view4428,
                                           D_5835fb0->view4418,
                                           D_5835fb0->view4430,
                                           D_5835fb0->view4438};
    context->CSSetShaderResources(0, 7, firstViews);
    context->setComputeShader(D_5835fb0->shader1278, 0, 0);
    context->DispatchAndWait(1, 1, 1);
    context->setComputeShader(D_5835fb0->shader1288, 0, 0);
    context->DispatchAndWait(across, down, 1);

    JsUnorderedAccessView *secondAccess[3] = {access20, access48, access50};
    context->CSSetUnorderedAccessViews(0, 3, secondAccess, 0);
    JsShaderResourceView *secondViews[8] = {view0,
                                            view1,
                                            view2,
                                            D_5835fb0->view4428,
                                            D_5835fb0->view4418,
                                            D_5835fb0->view4430,
                                            D_5835fb0->view4438,
                                            view68};
    context->CSSetShaderResources(0, 8, secondViews);
    context->setComputeShader(D_5835fb0->shader1298, 0, 0);
    context->Dispatch(groups58, down, 1);

    JsUnorderedAccessView *noAccess[6] = {};
    context->CSSetUnorderedAccessViews(0, 6, noAccess, 0);
    JsShaderResourceView *noViews[8] = {};
    context->CSSetShaderResources(0, 8, noViews);
    context->setComputeShader(0, 0, 0);
}
