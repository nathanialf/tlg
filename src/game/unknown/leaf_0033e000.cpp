/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7560.h"
#include "tlg_game_object05945a38.h"

/* derived name: the registered type of CondorAreaInfo */
extern Type00503fb0 *D_57ce1c0;

/* "CondorAreaSearch"'s constructor (0x33e000): the references and the
 * arrays empty, the flag 1 set, the area's record made, then the last
 * search and the debug fields cleared */
Object016c7560::Object016c7560(const Name &name) : Object016b9108(name)
{
    flags16 |= 1;
    areaInfo.set(D_5945a38->object(Name(), D_57ce1c0));

    unknown30 = 0;
    unknown34 = 0x7fffffff;
    unknown38 = 0x7fffffff;
    isNarrow = 0;
    isCharaInPillarArea = 0;
    isGoalInPillarArea = 0;
    charaSpaceRadius = 0.0f;
    unknown60 = 0;
    memset(visited, 0, sizeof(visited));
    debugType = 0;
    debugDisp = 0;
    debugWidth = 0;
    debugThr = 0;
    entity190.clear();
    entity198.clear();
}
