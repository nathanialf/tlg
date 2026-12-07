/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gamecamera.h"

/* derived name: the cameras' log (as Camera00614fb0 in leaf_00614fb0.cpp,
 * the same record) */
void FUN_00612220(Cameras057c9390 *cameras, int level, const char *format, ...);

/* derived names: the notice of the name taken down: the current one not yet
 * shown is marked 2, any other released and taken out of the notices; then
 * "[Del Notice] %s" logged at level 3 (FUN_0063b710 with the name at
 * +0x21e8) */
void FUN_00655080(GameCamera *self, const Name *name) /* derived name */
{
    for (unsigned i = 0; i < self->items21d0.size(); ++i) {
        Item016abfe8_21d0 *item = self->items21d0.at(i).get();
        if (item->name13c == *name) {
            if (self->name21c8 == *name && item->state144 == 0)
                item->state144 = 2;
            else
                self->items21d0.removeAt(i);
            break;
        }
    }
    FUN_00612220(self->cameras28, 3, "[Del Notice] %s\n", name->string());
}
