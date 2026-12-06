/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_pose0145a690.h"

/* derived name: the poser of FUN_013fccf0 (FramePoser013fccf0's fields, as
 * FUN_0145a690's object has them: the owner at +0x8, each link's joint at
 * +0x10, the links at +0x28, their count at +0x98). Not traced further. */
struct Object013fccf0 : Object0145a690 { /* derived name */
};

/* This file's limits (zeros until a start-up function writes them; not
 * traced). */
extern Vector0145a690 D_5ad0f90;

/* derived name: puts each link's node on its joint of the owner's pose
 * (poseNodes0145a690 with this file's limits) */
void FUN_013fccf0(Object013fccf0 *self) /* derived name */
{
    poseNodes0145a690(self, D_5ad0f90);
}
