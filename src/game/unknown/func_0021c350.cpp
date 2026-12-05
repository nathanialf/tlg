/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7250.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0021c350 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then the table of the collision
 * attributes (five named, each with its field of bits and its palette, the
 * sixth empty; FUN_00218e80 and the field readers of tlg_game_fieldtable.h
 * index it), then an empty counted reference (read by FUN_007d8e60 and ten
 * others), registered with its destructor (0x1346b00). */
extern const char *const D_179f740[]; /* the attributes' table of names; not traced */
extern const char D_155ff4f[34];
extern const char D_155ff71[27];
extern const char D_155ff8c[40];
extern const char D_155ffb4[34];
extern const char D_155ffd6[34];
extern const PaletteEntry01346910 D_179f2c0[];
extern const PaletteEntry01346910 D_179f4f0[];
extern const PaletteEntry01346910 D_179f530[];
extern const PaletteEntry01346910 D_179f6e0[];
extern const PaletteEntry01346910 D_179f710[];

Object016c7250 D_57ca430[6] = {
    Object016c7250(D_179f740, D_155ff4f, 0, 8, D_179f2c0),
    Object016c7250(D_179f740, D_155ff71, 8, 1, D_179f4f0),
    Object016c7250(D_179f740, D_155ff8c, 9, 5, D_179f530),
    Object016c7250(D_179f740, D_155ffb4, 14, 1, D_179f6e0),
    Object016c7250(D_179f740, D_155ffd6, 15, 1, D_179f710),
    Object016c7250(),
};

AtomicRef0045c470<Object016b9108> D_57ca570;
