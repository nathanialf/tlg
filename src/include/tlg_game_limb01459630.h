/* src/include/tlg_game_limb01459630.h: what the functions that set a limb's
 * record from the skeleton's rest poses share (FUN_01459630, FUN_01459de0 and
 * their copies, two for each rig's file; game region, docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_LIMB01459630_H
#define TLG_GAME_LIMB01459630_H

#include "tlg_math.h"
#include "tlg_libc.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_frame.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_placeframe.h"
#include "tlg_game_restpose013fc8f0.h"
#include "tlg_game_rotation.h"

/* derived name: a frame takes the rest pose of the index of the model's
 * skeleton data, rotation then position (each read again through the
 * skeleton's data: a vector stored may alias the pointer); takePose's form
 * (tlg_game_fade013d2490.h) without the turn to w not negative. The model is
 * read before the frame (0x1459e30; the side is extended in the loop's
 * preheader and on the bypass, 0x1459e1c and 0x1459e88, after the model's
 * address) and the index after it. */
static inline void takeRestPose(const FadeModel013d4610 *model, Frame016c1128 &frame,
                                int index) /* derived name */
{
    _mm_store_ps(&frame.unknown10.xyzw.x,
                 model->skeleton.data->restPoses.at(index).frame.rotation.xyzw.vector());
    _mm_store_ps(&frame.unknown0.x,
                 _mm_load_ps(&model->skeleton.data->restPoses.at(index).frame.position.x));
}

/* derived name: the distance between two frames' positions */
static inline float distance(const Float4A &a, const Float4A &b) /* derived name */
{
    return sqrtf(lengthSquared(a.x - b.x, a.y - b.y, a.z - b.z));
}

#endif
