/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_guide00b10ec0.h"
#include "tlg_game_object058325c8.h"

/* derived names: a callback whose address FUN_00b10ec0 takes (lea at
 * 0xb11d22): while the flag at 0x583260c is set (FUN_00b10510 and
 * FUN_00b127e0 set and clear it), answers whether the object the pointer at
 * 0x58325c8 holds has the int at +0x20a0 set and either of bits 6 and 7 of
 * its byte at +0x20a4, with the int at +0x67c of the object at 0x58325d8 at
 * 15; when it does not, the flag is cleared. Its arguments are not read and
 * not traced. The fields' meaning is not traced. */
/* local to the optimiser all the same (config/local_data.base.txt, D74);
 * FUN_00b10510's file only declares it */
bool D_583260c;

bool Guide00b10ec0::FUN_00b105c0() /* derived name */
{
    if (D_583260c) {
        if (D_58325c8->unknown20a0 != 0 && D_58325d8->unknown67c == 15 &&
            (D_58325c8->unknown20a4 & 0xc0) != 0)
            return true;
        D_583260c = false;
    }
    return false;
}
