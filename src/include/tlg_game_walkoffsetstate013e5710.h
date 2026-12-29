/* src/include/tlg_game_walkoffsetstate013e5710.h: whether an instance's body plays a demo and whether
 * its walk's offset is on, in line in FUN_013e5710 (leaf_013e5710.cpp) and in FUN_01282210 (0x128238e
 * to 0x12823ee) (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_WALKOFFSETSTATE013E5710_H
#define TLG_GAME_WALKOFFSETSTATE013E5710_H

#include "tlg_game_charactersensorext.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object016ac7c8.h"

/* the first record's action, 0x24 to 0x26, as leaf_00a8fd10.cpp's Entry00a8fd10 */
inline bool Object013cd320::isDemoPlaying() const
{
    const Target0059d4e0 *target = body20->target380.get();
    if (target == 0 || target->limitCount == 0)
        return false;
    const Limits0059d4e0 *first = target->limits[0];
    return first && first->action >= 0x24 && first->action <= 0x26;
}

inline int Object013cd320::isWalkOffsetOn() const
{
    if (isDemoPlaying()) {
        const Object016ac7c8 *proxy = static_cast<const Object016ac7c8 *>(componentd0);
        return proxy ? proxy->demoOffset.unknown8 != 0 : 0;
    }
    return static_cast<const CharacterSensorExt *>(componentc8)->move.recordC0.isDetect;
}

#endif
