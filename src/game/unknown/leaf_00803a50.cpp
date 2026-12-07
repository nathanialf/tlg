/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae088.h"

extern const char D_1596df9[7];
extern const char D_1596e00[7];
extern const char D_1596e07[17];
extern const char D_1596e18[8];
extern const char D_1596e20[11];
extern const char D_1596e2b[8];
extern const char D_15c8db4[7];
extern const char D_15a77d1[8];
extern const char D_1596e33[7];

/* derived names: the name of the demo an object is in, by the object's name
 * (its index, the name +0xc of the object the callers hold): the names at
 * +0x2e38, +0x2e3c and +0x2e40 of the owner (the pointer at +0x260 of the
 * sequences, FUN_007fa080 and FUN_007ff7e0) give their own; any other name
 * by what its string holds (a light of the enemy condor, its tail, a condor,
 * a soldier); the empty name for none of them. Each made as a copy of its
 * string (literal false). The callers construct it on their frames
 * (`lea rdi, [rbp-0x3090]` at 0x7fd970) and read the name back; nothing
 * returned (the last release a tail call). */
struct DemoName00803a50 { /* derived name */
    DemoName00803a50(const Object016ae088 *owner, unsigned index);

    Name name; /* +0x0 */
};

DemoName00803a50::DemoName00803a50(const Object016ae088 *owner, unsigned index)
{
    if (owner->name2e38.index == index) {
        name = Name(D_1596df9, false);
    } else if (owner->name2e3c.index == index) {
        name = Name(D_1596e00, false);
    } else if (owner->name2e40.index == index) {
        name = Name(D_1596e00, false);
    } else {
        const char *string = D_17ac870[index].string0;
        if (strstr(string, D_1596e07))
            name = Name(D_1596e18, false);
        else if (strstr(string, D_1596e20))
            name = Name(D_1596e2b, false);
        else if (strstr(string, D_15c8db4))
            name = Name(D_1596e00, false);
        else if (strstr(string, D_15a77d1))
            name = Name(D_1596e33, false);
    }
}
