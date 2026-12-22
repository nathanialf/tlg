/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00ac5f70 is the static initializer of the file of the
 * mode "AIMODE_SOL_Helmet" (FUN_00ac34f0, FUN_00ac5030). It builds the
 * vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then, in this order, an empty name and
 * the names of the head's joint and of the mode, the distance and the five
 * points of the transit's path (read by FUN_00ac34f0: 0xac402e, 0xac4219),
 * the helmet node's name, an offset and an angle in degrees, and the
 * locators' name, each name registered with Name's destructor (0x1331800). */

/* derived names: a value set by its constructor: the initializer stores
 * 0.15 at run time (0xac6160), where a plain float would be static data */
struct Value0582b83c { /* derived name */

    explicit Value0582b83c(float value) : value(value) {}

    float value;
};

extern const char D_15cb21f[8];
extern const char D_15a7c68[18];
extern const char D_15a7c7a[29];
extern const char D_15a7c97[32];

/* the names other files read (leaf_00ac5030.cpp) */
extern const Name D_582b830;
extern const Name D_582b838;

const Name D_582b838; /* derived name: the locator name a transit's locators are given */
Name D_582b834(D_15cb21f, false); /* derived name */
Name D_582b910(D_15a7c68, false); /* derived name: the mode's name (leaf_00ac5f60.cpp) */
Value0582b83c D_582b83c(0.15f);   /* derived name: the distance compared at 0xac402e */

/* derived name: the path's points, the last the first again */
Float4A D_582b860[5] = {Float4A(0.0690808f, -0.00683645f, -0.000400009f, 1.0f),
                        Float4A(0.069f, -0.007f, 0.0f, 1.0f),
                        Float4A(0.06008075f, -0.0064364476f, 0.0f, 1.0f),
                        Float4A(0.069080755f, -0.0064364476f, 0.0f, 1.0f),
                        Float4A(0.0690808f, -0.00683645f, -0.000400009f, 1.0f)};

Name D_582b840(D_15a7c7a, false);              /* derived name: the helmet node's name */
Float4A D_582b8b0(0.02f, 0.004f, 0.0f, 1.0f);  /* derived name: read at 0xac3aee */
Float4A D_582b8c0(-90.0f, -90.0f, 0.0f, 1.0f); /* derived name: degrees, read at 0xac45f2 */
const Name D_582b830(D_15a7c97, false);        /* derived name: the locators' name */
