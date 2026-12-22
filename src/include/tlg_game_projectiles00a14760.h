/* src/include/tlg_game_projectiles00a14760.h: the projectiles the physics
 * holds, as far as the script's list of them goes (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PROJECTILES00A14760_H
#define TLG_GAME_PROJECTILES00A14760_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"

struct Owner00a14760 { /* derived name */
    u8 unknown0[0xc];
    Name name; /* +0xc */
};

struct Projectile00a14760 { /* derived name */
    u8 unknown0[0x28];
    Owner00a14760 *owner; /* +0x28 */
    int unknown30;        /* +0x30 */
    u8 unknown34[0x48];
    bool unknown7c; /* +0x7c */
};

/* derived names: an entry of the projectiles' list, 0xf0 bytes, the
 * projectile at +0xd0 (FUN_009ff4d0: `imul rdx, rax, 0xf0; mov rcx, [rcx +
 * rdx + 0xd0]`); the rest is not traced */
struct Entry009ff4d0 { /* derived name */
    u8 unknown0[0xd0];
    Projectile00a14760 *projectile; /* +0xd0 */
    u8 unknownd8[0x18];
};

/* derived names: the projectiles held at +0x10 under the array's own lock
 * (+0x24); the rest is not traced */
struct Projectiles00a14760 { /* derived name */
    u8 unknown0[0x10];
    Array01343a80<Entry009ff4d0> entries; /* +0x10 */
};

/* derived name: the projectiles listed (leaf_009ff4d0.cpp) */
void FUN_009ff4d0(Projectiles00a14760 *projectiles, Array01343a80<Projectile00a14760 *> *list);

#endif
