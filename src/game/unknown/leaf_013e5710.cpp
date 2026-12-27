/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_charactersensorext.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_owner00f707b0.h"
#include "tlg_game_walkoffset013e5710.h"

/* the first record's action, 0x24 to 0x26, as leaf_00a8fd10.cpp's Entry00a8fd10 */
inline bool Object013cd320::isDemoPlaying() const
{
    const Target0059d4e0 *target = body20->target380.get();
    if (target == 0 || target->limitCount == 0)
        return false;
    const Limits0059d4e0 *first = target->limits[0];
    return first && first->action >= 0x24 && first->action <= 0x26;
}

inline bool Object013cd320::isDemoOffsetOn() const
{
    const Object016ac7c8 *proxy = static_cast<const Object016ac7c8 *>(componentd0);
    return proxy && proxy->demoOffset.unknown8;
}

inline int Object013cd320::isWalkOffsetOn() const
{
    if (isDemoPlaying()) {
        const Object016ac7c8 *proxy = static_cast<const Object016ac7c8 *>(componentd0);
        return proxy ? proxy->demoOffset.unknown8 != 0 : 0;
    }
    return static_cast<const CharacterSensorExt *>(componentc8)->move.recordC0.isDetect;
}

inline void Object013cd320::walkOffset(Float4A &out) const
{
    if (isDemoPlaying()) {
        if (isDemoOffsetOn()) {
            const Object016ac7c8 *proxy = static_cast<const Object016ac7c8 *>(componentd0);
            const float rate = owner28->rateOf(name30)->values.rate;
            out.set(rate * proxy->demoOffset.unknown290.x, rate * proxy->demoOffset.unknown290.y,
                    rate * proxy->demoOffset.unknown290.z, proxy->demoOffset.unknown290.w);
        } else {
            out.set(0.0f, 0.0f, 0.0f, 0.0f);
        }
    } else if (isWalkOffsetOn()) {
        out = static_cast<const CharacterSensorExt *>(componentc8)
                  ->move.record0.trackingPointVelocity;
    } else {
        out.set(0.0f, 0.0f, 0.0f, 0.0f);
    }
}

/* FUN_013e5710: the instance's walk offset when it is on, else zero (eleven callers) */
void FUN_013e5710(Float4A &out, const Object013cd320 *instance) /* derived name */
{
    if (!instance->isWalkOffsetOn()) {
        out.set(0.0f, 0.0f, 0.0f, 0.0f);
        return;
    }
    instance->walkOffset(out);
}
