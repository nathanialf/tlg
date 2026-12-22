/* src/include/tlg_game_layerposer013fcfd0.h: the poser of five joints whose
 * frames FUN_013fcfd0 and FUN_013fd770 set (func_0108cf60.cpp; game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_LAYERPOSER013FCFD0_H
#define TLG_GAME_LAYERPOSER013FCFD0_H

#include "tlg_game_fade013d2490.h"
#include "tlg_game_fadeparam013f9ca0.h"
#include "tlg_game_frames013fb310.h"

/* derived names: the pose of one layer of the model, its joints' poses from
 * +0x10 (as many as the skeleton has) */
struct LayerPose013fd770 { /* derived name */
    u8 unknown0[0x10];
    FadePose013d4610 poses[1]; /* +0x10 */
};

/* derived name: the poses of the model's layer `layer`, none past the last
 * (`mov edi, 0; cmp dword [rbx+0x100], 5; jb` at 0x13fd860) */
inline const FadePose013d4610 *layerPoses(const FadeModel013d4610 *model,
                                          unsigned layer) /* derived name */
{
    const ParamElementSet013f9ca0 *set = model->skeleton.layers;
    return layer < set->layerCount ? set->layers[layer].pose->poses : 0;
}

/* derived name: takePose from a layer's pose, the layer found again for the
 * position and for the rotation (0x13fd865, 0x13fd8a6) */
inline void takeLayerPose(Frame016c1128 &frame, const FadeModel013d4610 *model, unsigned layer,
                          int index) /* derived name */
{
    frame.unknown0 = layerPoses(model, layer)[index].position;
    frame.unknown10.xyzw = layerPoses(model, layer)[index].rotation;
    makeWPositive(frame.unknown10.xyzw);
}

/* derived names: the state whose int at +0x88 asks for the fourth frame too
 * and whose float at +0x8c is the blend FUN_013fd770 reads */
struct PoserState013fcfd0 { /* derived name */
    u8 unknown0[0x88];
    int unknown88; /* +0x88 */
    float blend;   /* +0x8c */
};

/* derived names: the poser of FUN_013fcfd0, 0x170 bytes (FUN_0107b510 makes
 * two, at +0x1140 and +0x12b0): a vector poser with a state at +0x160 */
struct LayerPoser013fcfd0 : VectorPoser01404660 { /* derived name */
    u8 unknownb8[0x160 - sizeof(VectorPoser01404660)];
    PoserState013fcfd0 *state; /* +0x160 */
};

#endif
