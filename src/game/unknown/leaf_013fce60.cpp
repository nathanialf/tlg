/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_pose0145a690.h"

/* derived name: the poser of FUN_013fce60, a copy of FUN_013fccf0 in another
 * file (the same fields; the two functions are equal but for their
 * addresses and limits). Not traced further. */
struct Object013fce60 : Object0145a690 { /* derived name */
};

/* This file's limits (zeros until a start-up function writes them; not
 * traced). */
extern Vector0145a690 D_5ad0f90;

/* derived name: puts each link's node on its joint of the owner's pose
 * (poseNodes0145a690 with this file's limits) */
void FUN_013fce60(Object013fce60 *self) /* derived name */
{
    poseNodes0145a690(self, D_5ad0f90);
}
