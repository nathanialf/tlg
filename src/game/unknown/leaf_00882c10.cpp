/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016af2d8.h"

/* derived names: slot 11 of the game menu: the mode at +0x210 set to the
 * case plus one (cases 0 to 4, a jump table) and, when asked, that case's
 * member reset (the groups at +0xa0 and +0xc0, the records at +0xe0 and
 * +0x110, the elements at +0x178); then +0x218 and +0x214 cleared */
// NONMATCHING: 418 bytes against 434 (round 2022S, one compile and a mini with leaf_01372960.cpp): the
// groups' reset (cases 0 and 1) stays a call here: the unit stage inlines clear(0) into
// Group00880310::reset, which is then too costly to inline (func_0087fe50.cpp's class: the base's file
// has more call sites of clear); the base inlines the reset, keeps clear a call and merges the two
// cases' calls. The rest is the base's form
void FUN_00882c10(Object016af2d8 *self, int mode, bool reset)
{
    switch (mode) {
    case 0:
        self->unknown210 = 1;
        if (reset)
            self->groupa0.reset();
        break;
    case 1:
        self->unknown210 = 2;
        if (reset)
            self->groupc0.reset();
        break;
    case 2:
        self->unknown210 = 3;
        if (reset)
            self->recorde0.reset();
        break;
    case 3:
        self->unknown210 = 4;
        if (reset)
            self->record110.reset();
        break;
    case 4:
        self->unknown210 = 5;
        if (reset)
            self->elements178.reset();
        break;
    }
    self->unknown218 = 0;
    self->unknown214 = false;
}
