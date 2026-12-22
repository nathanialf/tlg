/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object05945a38.h"
#include "tlg_game_soundsourceliner.h"

/* called twice by FUN_00a46330 with its second and third entities */
void FUN_00b51aa0(SoundSourceLiner *liner, Object016b85e0 *entity) /* derived name */
{
    SoundSourceElement *element =
        static_cast<SoundSourceElement *>(D_5945a38->object(Name("SoundSourceElement"), Name()));
    if (element) {
        FUN_00c55dd0(element, liner, 0);
        FUN_00b4d190(element, entity);
        element->flags16 |= 1;
        liner->elements.pushOwned(Ref00503fb0<SoundSourceElement>(element));
    }
}
