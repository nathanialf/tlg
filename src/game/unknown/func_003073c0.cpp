/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"

extern const char D_15cb0f3[13];
extern const char D_15ca27a[9];
extern const char D_15ca28d[10];
extern const char D_15cb266[10];
extern const char D_15cb25c[10];
extern const char D_15cb254[8];

/* derived name: a function of 24753 bytes whose own list of six names
 * (0x57cd0b0, its guard at 0x57cd0a0, built at 0x30ca45 on the first call)
 * is destroyed by the array destructor the compiler writes for it
 * (0x3156d0). */
// NONMATCHING: only the function's static list is written; the body (24753 bytes) and the
// signature are not recovered
void FUN_003073c0() /* derived name */
{
    static Name D_57cd0b0[] = {Name(D_15cb0f3), Name(D_15ca27a), Name(D_15ca28d),
                               Name(D_15cb266), Name(D_15cb25c), Name(D_15cb254)};
}
