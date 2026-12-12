/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b1c18.h"
#include "tlg_game_object016ce208.h"
#include "tlg_game_treasure.h"
#include "tlg_game_trophysetting.h"

void FUN_00cb5f90(Trophies00cb5f90 *trophies, const char *name); /* derived name */
void FUN_00a26540(Object016b1c18 *member);                       /* derived name */
void FUN_00a26130(Object016b1c18 *member);                       /* derived name */

/* derived name: the save record at the game's end: the perpetual data's
 * "treasurePoint" raised by the condor state's count at +0x178, the
 * progress's "Stage" and "Scene" emptied, the speed-run trophies given
 * where "playableSec" is within each of the trophy setting's three limits
 * and the spears' one where "condorPainCounter" is within
 * "minimumPainCounter", the breakable's records emptied and given the
 * record "dummySave" again (as FUN_00a17bb0 does), "TROPHY_Finish_Game"
 * given, and "TROPHY_No_Continue_Clear" with no game over counted; then
 * the lap counted, "numGameover" and "numCaptured" cleared, the int at
 * +0x30 of the treasure table cleared when there is one, FUN_00a26540 and
 * the save (FUN_00a26130). Returns 1. */
int FUN_00a26c10(Object016b1c18 *self) /* derived name */
{
    self->PerpetualData.get()->treasurePoint +=
        self->GameProgress.get()->CondorState.get()->condorEatBarrelTotalNum;
    Object016ce240 *progress = self->GameProgress.get();
    progress->Stage = Name();
    progress->Scene = Name();
    if (float(progress->playableSec) <= FUN_00a285e0()->speedrunLv3)
        FUN_00cb5f90(D_5938c40->trophies, "TROPHY_Fastest_Speed_Run");
    if (float(progress->playableSec) <= FUN_00a285e0()->speedrunLv2)
        FUN_00cb5f90(D_5938c40->trophies, "TROPHY_Fast_Speed_Run");
    if (float(progress->playableSec) <= FUN_00a285e0()->speedrunLv1)
        FUN_00cb5f90(D_5938c40->trophies, "TROPHY_Speed_Run");
    if (progress->condorPainCounter <= FUN_00a285e0()->minimumPainCounter)
        FUN_00cb5f90(D_5938c40->trophies, "TROPHY_Pull_out_Spears");
    if (Object016ce208 *breakable = progress->GameProgress_Breakable.get()) {
        breakable->array28.clear();
        static Name D_5826f20("dummySave", false);
        static Name D_5826f30("dummySave", false);
        breakable->FUN_00a174c0(D_5826f20, D_5826f30);
    }
    Object016ce308 *perpetual = self->PerpetualData.get();
    FUN_00cb5f90(D_5938c40->trophies, "TROPHY_Finish_Game");
    if (perpetual->numGameover == 0)
        FUN_00cb5f90(D_5938c40->trophies, "TROPHY_No_Continue_Clear");
    ++perpetual->lap;
    perpetual->numGameover = 0;
    perpetual->numCaptured = 0;
    if (D_5827190)
        D_5827190->unknown30 = 0;
    FUN_00a26540(self);
    FUN_00a26130(self);
    return 1;
}
