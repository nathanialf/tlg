/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9108_inline.h"
#include "tlg_game_object016bac50.h"
#include "tlg_game_object016d2710.h"
#include "tlg_game_object016d2748.h"
#include "tlg_game_object05945a38.h"
#include "tlg_libc.h"

extern Type00503fb0 *D_598a058; /* derived name: the type of Object016d26d8 (SwingParam) */

/* derived name: the fur buffer's slot 6 (0x16bac90): how its hair swings,
 * by the name of what it is on. On the costumes "_C14_" and "_C07_" the
 * first two parameters of its SwingType are made stiff and held to 5 to
 * each side; then its FurType's two SwingParams, each made where there is
 * none, are filled, held to 15 to each side on those two costumes */
void Object016bac50::FUN_00d84cc0(const Object016b9108 *owner)
{
    const char *name = owner->name.string();
    const bool narrow = strstr(name, "_C14_") || strstr(name, "_C07_");
    if (narrow) {
        Object0134f620 &params = static_cast<Object016d2710 *>(held120.get())->record28;
        Object016d26d8 *first = static_cast<Object016d26d8 *>(params.at(0).get());
        Object016d26d8 *second = static_cast<Object016d26d8 *>(params.at(1).get());
        first->hardnessRoot = 5.0f;
        second->hardnessRoot = 5.0f;
        first->angleLimitMin = Float4A(-5.0f, -5.0f, -5.0f, 1.0f);
        second->angleLimitMin = Float4A(-5.0f, -5.0f, -5.0f, 1.0f);
        first->angleLimitMax = Float4A(5.0f, 5.0f, 5.0f, 1.0f);
        second->angleLimitMax = Float4A(5.0f, 5.0f, 5.0f, 1.0f);
    }

    /* the type read again behind the making (0xd84da6, 0xd84ef8) */
    Object016d26d8 *param = static_cast<Object016d26d8 *>(
        static_cast<Object016d2748 *>(held128.get())->unknownc8.get());
    if (!param) {
        param = static_cast<Object016d26d8 *>(FUN_00cbc5a0(D_5945a38, D_598a058, Name(), 0));
        static_cast<Object016d2748 *>(held128.get())->unknownc8.set(param);
    }
    param->thresholdMin = 10000.0f;
    param->thresholdMax = 10000.0f;
    param->threshold = 10000.0f;
    param->interpolationTime = 1.0f;
    param->hardnessRoot = 0.03f;
    param->hardnessTip = 0.0f;
    param->hardnessTwist = 0.15f;
    param->friction = 0.9f;
    param->gravityInfluence = 0.0f;
    param->angleLimitMin = Float4A(-120.0f, -120.0f, -90.0f, 1.0f);
    param->angleLimitMax = Float4A(-5.0f, 120.0f, 90.0f, 1.0f);
    param->angleLimitBounciness = 0.0f;
    if (narrow) {
        param->angleLimitMin = Float4A(-15.0f, -15.0f, -15.0f, 1.0f);
        param->angleLimitMax = Float4A(15.0f, 15.0f, 15.0f, 1.0f);
    }

    param = static_cast<Object016d26d8 *>(
        static_cast<Object016d2748 *>(held128.get())->unknownd0.get());
    if (!param) {
        param = static_cast<Object016d26d8 *>(FUN_00cbc5a0(D_5945a38, D_598a058, Name(), 0));
        static_cast<Object016d2748 *>(held128.get())->unknownd0.set(param);
    }
    param->thresholdMin = 10000.0f;
    param->thresholdMax = 10000.0f;
    param->threshold = 10000.0f;
    param->interpolationTime = 1.0f;
    param->hardnessRoot = 0.03f;
    param->hardnessTip = 0.0f;
    param->hardnessTwist = 0.15f;
    param->friction = 0.95f;
    param->gravityInfluence = 0.08f;
    param->angleLimitMin = Float4A(-120.0f, -120.0f, -90.0f, 1.0f);
    param->angleLimitMax = Float4A(-5.0f, 120.0f, 90.0f, 1.0f);
    param->angleLimitBounciness = 0.0f;
    if (narrow) {
        param->angleLimitMin = Float4A(-15.0f, -15.0f, -15.0f, 1.0f);
        param->angleLimitMax = Float4A(15.0f, 15.0f, 15.0f, 1.0f);
    }
}
